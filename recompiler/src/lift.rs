// x86-32 -> C lifter.
//
// Each guest function becomes `void f_XXXXXXXX(X2Cpu *c)`. General-purpose
// registers and EFLAGS bits are C locals (clang drops dead flag computations),
// spilled to `c` around anything that can observe them: calls, returns and
// runtime helpers. x87/SSE/MMX state lives in `c`.
//
// Generated code relies on the inline helpers in runtime/include/x2/recomp.h.
use std::cell::Cell;
use std::collections::{BTreeMap, BTreeSet};

use crate::cs::*;
use crate::discover::{Discovery, Function, Insn as DInsn, Kind};
use crate::pe::Image;

/// An instruction the lifter cannot translate; the reason goes into report.txt.
pub struct Unsupported(pub String);
pub type R<T> = Result<T, Unsupported>;

pub fn unsup<T>(why: impl Into<String>) -> R<T> {
    Err(Unsupported(why.into()))
}

const R32: [&str; 8] = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"];

fn r16(n: &str) -> Option<&'static str> {
    Some(match n {
        "ax" => "eax",
        "cx" => "ecx",
        "dx" => "edx",
        "bx" => "ebx",
        "sp" => "esp",
        "bp" => "ebp",
        "si" => "esi",
        "di" => "edi",
        _ => return None,
    })
}
fn r8l(n: &str) -> Option<&'static str> {
    Some(match n {
        "al" => "eax",
        "cl" => "ecx",
        "dl" => "edx",
        "bl" => "ebx",
        _ => return None,
    })
}
fn r8h(n: &str) -> Option<&'static str> {
    Some(match n {
        "ah" => "eax",
        "ch" => "ecx",
        "dh" => "edx",
        "bh" => "ebx",
        _ => return None,
    })
}

pub fn ut(s: i32) -> &'static str {
    match s {
        1 => "u8",
        2 => "u16",
        8 => "u64",
        _ => "u32",
    }
}
pub fn sty(s: i32) -> &'static str {
    match s {
        1 => "s8",
        2 => "s16",
        8 => "s64",
        _ => "s32",
    }
}
pub fn mask(s: i32) -> u64 {
    if s >= 8 {
        !0
    } else {
        (1u64 << (s * 8)) - 1
    }
}

pub fn cond(c: &str) -> Option<&'static str> {
    Some(match c {
        "o" => "of",
        "no" => "!of",
        "b" => "cf",
        "ae" => "!cf",
        "e" => "zf",
        "ne" => "!zf",
        "be" => "(cf|zf)",
        "a" => "(!cf&&!zf)",
        "s" => "sf",
        "ns" => "!sf",
        "p" => "PF()",
        "np" => "!PF()",
        "l" => "(sf!=of)",
        "ge" => "(sf==of)",
        "le" => "(zf||sf!=of)",
        "g" => "(!zf&&sf==of)",
        _ => return None,
    })
}

fn is_r32(n: &str) -> bool {
    R32.contains(&n)
}

pub const SPILL: &str = "SPILL();";
pub const RELOAD: &str = "RELOAD();";

#[derive(Default)]
pub struct Out {
    pub lines: Vec<String>,
    pub falls: bool,
}

impl Out {
    fn new() -> Out {
        Out { lines: Vec::new(), falls: true }
    }
}

pub struct Lifter<'a> {
    img: &'a Image,
    disc: &'a Discovery<'a>,
    cs: Cs,
    cur_addr: Cell<u32>, // instruction being lifted (back-edge detection)
    /// lift routines x2recomp would otherwise replace with natives (--no-natives)
    pub natives: bool,
    pub unsupported: BTreeMap<String, i32>, // "mnemonic (reason)" -> count
    // Functions whose callers read EFLAGS set by the callee (hand-written CRT asm:
    // "call _load_arg / jz special"). They save the flags at ret (SPILLF) and
    // their direct call sites reload them (RELOADF). Run before lift_function.
    pub flag_exporters: BTreeSet<u32>,
    // Functions that read EFLAGS set by their caller (_RTC_CheckEsp): call sites
    // SPILLF before the call, the function RELOADFs at entry (same pass).
    pub flag_importers: BTreeSet<u32>,
}

// ------------------------------------------------------------------ emission

// Accesses through esp are thread-private: rewrite RD32(esp.. / WR8((u32)(esp.. to the
// plain RDS/WRS forms so only shared memory pays for x86 ordering (X2_TSO).
fn stack_plain(line: &str) -> String {
    let mut l = line.as_bytes().to_vec();
    let at = |l: &[u8], p: usize, s: &str| l.len() >= p + s.len() && &l[p..p + s.len()] == s.as_bytes();
    let word = |c: u8| c.is_ascii_alphanumeric() || c == b'_';
    let mut p = 0;
    while let Some(off) = l[p.min(l.len())..].iter().position(|&c| c == b'R' || c == b'W') {
        p += off;
        let next = (|| {
            if !at(&l, p, "RD") && !at(&l, p, "WR") {
                return None;
            }
            if p > 0 && word(l[p - 1]) {
                return None;
            }
            let mut q = p + 2;
            if q < l.len() && l[q] == b'F' {
                q += 1;
            }
            let digits = q;
            while q < l.len() && l[q].is_ascii_digit() {
                q += 1;
            }
            if q == digits || q >= l.len() || l[q] != b'(' {
                return None;
            }
            let mut r = q + 1;
            if at(&l, r, "(u32)(") {
                r += 6;
            }
            if !at(&l, r, "esp") || (r + 3 < l.len() && word(l[r + 3])) {
                return None;
            }
            Some(q)
        })();
        if let Some(q) = next {
            l.insert(p + 2, b'S');
            p = q + 1;
        }
        p += 1;
    }
    String::from_utf8(l).unwrap()
}

// MSVC's _setjmp3: saves ebp ebx edi esi esp and the return address into the buffer, then the
// 'VC20' cookie (Goketsuji Ichizoku Matsuri Senzo Kuyou's task system longjmps to it)
const SETJMP3: [u8; 31] = [
    0x8b, 0x54, 0x24, 0x04, 0x89, 0x2a, 0x89, 0x5a, 0x04, 0x89, 0x7a, 0x08, 0x89, 0x72, 0x0c, 0x89, 0x62, 0x10, 0x8b,
    0x04, 0x24, 0x89, 0x42, 0x14, 0xc7, 0x42, 0x20, 0x30, 0x32, 0x43, 0x56,
];

// ------------------------------------------------------------ flags across calls
// Flags are C locals, so they do not survive a call. Compiled code never needs
// them to, but hand-written runtime asm does (MSVC's x87 math: "call _load_arg"
// sets ZF, the caller branches on it). Find the callees whose flags are read
// after the call and make them hand the flags back through X2Cpu.
const F_CF: u32 = 1;
const F_ZF: u32 = 2;
const F_SF: u32 = 4;
const F_OF: u32 = 8;
const F_PF: u32 = 16;
const F_AF: u32 = 32;
const F_ALL: u32 = 63;

#[derive(Default)]
struct FlagUse {
    test: u32,
    write: u32,
}

fn flag_use(d: &Insn) -> FlagUse {
    let mut u = FlagUse::default();
    if d.groups().contains(&GRP_FPU) {
        // detail holds FPU flags instead of EFLAGS
        let m = d.mnemonic();
        if m.starts_with("fcomi") || m.starts_with("fucomi") {
            u.write = F_ZF | F_PF | F_CF;
        }
        if m.starts_with("fcmov") {
            u.test = F_CF | F_ZF | F_PF;
        }
        return u;
    }
    let e = d.eflags();
    let map: [(u64, u64, u64, u64, u64, u32); 6] = [
        (EF_TEST_CF, EF_MODIFY_CF, EF_RESET_CF, EF_SET_CF, EF_UNDEFINED_CF, F_CF),
        (EF_TEST_ZF, EF_MODIFY_ZF, EF_RESET_ZF, EF_SET_ZF, EF_UNDEFINED_ZF, F_ZF),
        (EF_TEST_SF, EF_MODIFY_SF, EF_RESET_SF, EF_SET_SF, EF_UNDEFINED_SF, F_SF),
        (EF_TEST_OF, EF_MODIFY_OF, EF_RESET_OF, EF_SET_OF, EF_UNDEFINED_OF, F_OF),
        (EF_TEST_PF, EF_MODIFY_PF, EF_RESET_PF, EF_SET_PF, EF_UNDEFINED_PF, F_PF),
        (EF_TEST_AF, EF_MODIFY_AF, EF_RESET_AF, EF_SET_AF, EF_UNDEFINED_AF, F_AF),
    ];
    for (test, md, reset, set, undef, bit) in map {
        if e & test != 0 {
            u.test |= bit;
        }
        if e & (md | reset | set | undef) != 0 {
            u.write |= bit;
        }
    }
    u
}

// ---- native replacements ------------------------------------------------------
// Hot statically linked library routines, recognised by their machine code, get
// a body that calls a native implementation (runtime/src/natives.c) instead of
// being lifted. Each signature is the routine's bytes; '..' bytes are skipped
// (relocated addresses), and their values are passed to the native as arguments.
struct NativeSig {
    name: &'static str,
    call: &'static str,                    // native function; arguments: c, then the u32s at `args`
    bytes: &'static [(u32, &'static str)], // offset, hex pattern
    args: &'static [u32],                  // offsets of u32 operands passed through
}

const NATIVE_SIGS: &[NativeSig] = &[
    // zlib 1.2.3 inflate_fast, MSVC /O2 (identical in KOF XII, XIII and XIII
    // Climax apart from the three error-message addresses)
    NativeSig {
        name: "zlib inflate_fast",
        call: "x2n_inflate_fast",
        bytes: &[
            (0x000, "83ec3c535556578b4c24508b411c8b51048b58388b2983ed018d542afb895424148b710c8b49108bd12b54245483ee01"),
            (0x41e, "c74118"),
            (0x425, "c7021b000000"),
            (0x431, "c74018"),
            (0x44f, "c74018"),
        ],
        args: &[0x421, 0x434, 0x452],
    },
    // byte fill loop, unoptimised: for (; n; n--) *dst++ = *val (KOF XIII Climax)
    NativeSig {
        name: "byte fill",
        call: "x2n_fill8",
        bytes: &[(0x000, "558beceb128b450c83e80189450c8b4d0883c101894d08837d0c00760c8b55088b45108a08880aebdc5dc3")],
        args: &[],
    },
    // BlazBlue CS sprite RLE expander (0x41f860): most of its load hitches
    NativeSig {
        name: "BlazBlue sprite RLE",
        call: "x2n_bb_rle",
        bytes: &[(
            0x000,
            concat!(
                "83ec0c8b4424208b542418558b6c242c8d0c283bd1894c241c7f048954241c0faf44242885c0c7442404000000",
                "008944240c0f8e46010000538b5c2424565790396c24280f8e310100008b44244483f804750b8b4424208b08",
                "83c004eb1b83f8"
            ),
        )],
        args: &[],
    },
    // BlazBlue CT's version of the same expander (0x41b440)
    NativeSig {
        name: "BlazBlue CT sprite RLE",
        call: "x2n_bbct_rle",
        bytes: &[(
            0x000,
            concat!(
                "83ec108b4424248b54242c568b7424208d0c103bf157894c242c7f048974242c8b7c24300fafc785c0c744240c00",
                "000000894424140f8e2c010000538b5c242c55395424340f8e1a"
            ),
        )],
        args: &[],
    },
    // Arcana Heart 3's LZ decompressor over 16-bit words (0x416c50, unoptimised): most of
    // its scene loads. The whole routine, which has no relocated operands.
    NativeSig {
        name: "Arcana Heart 3 LZ",
        call: "x2n_ah3_lz",
        bytes: &[(
            0x000,
            concat!(
                "558bec83ec2456c745e400000000c745f000000000c745ec00000000c745f4000000008b45ec3b45100f8d04",
                "010000837df00075218b4dec8b550c0fb7044ad1e08945e48b4dec83c101894decc745f00f000000eb118b55",
                "e4d1e28955e48b45f083e8018945f08b4dec8b550c668b044a668945e08b4dec83c101894dec8b55e481e200",
                "000100751c8b45f48b4d08668b55e0668914418b45f483c0018945f4e9890000000fb74de0c1f90c83e10f83",
                "c102894de88b55f48b45088d0c50894ddc8b55f483ea010fb745e025ff0f00002bd08b4d088d14518955fc8b",
                "45dc8b4dfc668b116689108b45dc8b4dfc668b510266895002c745f802000000eb098b45f883c0018945f88b",
                "4df83b4de87d168b55f88b45dc8b4df88b75fc668b0c4e66890c50ebd98b55f40355e88955f4e9f0feffff33",
                "c05e8be55dc3"
            ),
        )],
        args: &[],
    },
];

// ---- byte patches ----------------------------------------------------------------
// Code patched before discovery, found by a unique byte pattern (exec sections).
// Each fixes a behaviour that is wrong under the runtime, not the game logic, or a default
// that doesn't suit play at home (KOF XIII's language).
struct BytePatch {
    name: &'static str,
    pattern: &'static str, // hex
    offset: u32,           // into the pattern
    bytes: &'static str,   // hex, replaces bytes at offset
}

const PATCHES: &[BytePatch] = &[
    // SSF4 AE frame limiter (0x611280): spins Sleep(0)/QueryPerformanceCounter
    // until 1/60 s has passed since its last frame. The runtime already paces
    // the game to the display; two clocks beating against each other lose a
    // frame whenever the spin overruns the frontend's tick. jbe -> jmp skips
    // the spin and keeps the lateness bookkeeping after it.
    BytePatch {
        name: "SSF4 AE frame limiter spin",
        pattern: "f30f108eac010000f30f109eb00100000f2fd90f82b60000000f2f44241076686a00ff15",
        offset: 0x1e,
        bytes: "eb",
    },
    // KOF Maximum Impact Regulation A main loop (0x40a8b0): spins on timeGetTime and runs a
    // frame each time elapsed ms * 60 passes 1000, so against the display's clock it ran two
    // frames back to back now and then (a third of the fights' frames came late on Android).
    // One frame per pass instead: the skip while under 1000 (jle at 0x40a92d) goes, and the
    // jump back to that check after a frame (0x40a9b2) falls through to the input polling.
    // The accumulator stays bounded: each pass adds about one frame's worth and takes one.
    BytePatch {
        name: "KOF MI frame pacing (skip)",
        pattern: "8b4de8894dfc817dece80300000f8e84000000",
        offset: 0xd,
        bytes: "909090909090",
    },
    BytePatch {
        name: "KOF MI frame pacing (one frame a pass)",
        pattern: "8b157006c10083c20189157006c100e96fffffff",
        offset: 0xf,
        bytes: "e900000000",
    },
    // Samurai Shodown: Edge of Destiny, a game.exe whose JVS start-up was taken out (0x401171
    // in main): the call that sets up the I/O board's polling (0x4a1de0) and the wait for its
    // first reply became NOPs. main then reads the board's data before any poll, and the
    // first function of its feature list (odd: HD) reads 0: the game runs in SD, 640x480.
    // The original call and wait come back, as in the game's launcher.exe.
    BytePatch {
        name: "Samurai Shodown EoD JVS start-up",
        pattern: "e8ca0b0a0085c074f7909090909090e8bb0b0a0083f80190906a00e82f0c0a00",
        offset: 9,
        bytes: "e8610c0a0090e8bb0b0a0083f80175f6",
    },
    // Samurai Shodown: Edge of Destiny frame limiter (0x4b63f0, before each Present): sleeps
    // until 1/60 s has passed since the last Present returned. The runtime paces Present
    // already; in RetroArch, Present returns when the frontend's frame starts, so each of
    // its frames waited the whole 1/60 s for the game and missed vsync now and then (15 in
    // 120 on the tablet). The limiter's rate (0x4b7402, the settings' 60) becomes 0, which
    // the game takes as no limit: xor eax, eax.
    BytePatch {
        name: "Samurai Shodown EoD frame limiter",
        pattern: "8b0d60776703578b3dd0766703e839e7feff508bcfe8e1edffff",
        offset: 0xd,
        bytes: "33c0909090",
    },
    // Samurai Shodown: Edge of Destiny file worker (0x4ab8e0, a thread polling with Sleep(0)):
    // each pass copies the request's state (+4), step (+8) and substep (+0xc), runs one step,
    // and stores them back, idle passes too. The main thread issues a request by storing step
    // 0, substep 0, then state 2. Two windows let the worker pair the new state with the
    // finished job's last step: it loaded the step before the state, and an idle pass stored
    // the old step back after the state had already been taken. It then reported the read
    // done without reading, and the settings loader checked the buffer as malloc left it:
    // zeros pass the checksum, the coins-per-credit setting became 0 and the coin task divided
    // by it (0x485f30). With sv\CONFIG.BIN missing the game tries it four times at start-up,
    // so this hit about 1 start in 4 with OpenGL (the thread timing differs with Metal). The
    // loads swap (state first, then the step stored before it), and an idle pass jumps to the
    // Sleep(0) and quit check at the top of the loop (0x4ab8ea) instead of storing back the
    // values it read.
    BytePatch {
        name: "Samurai Shodown EoD file worker load order",
        pattern: "8b0db87767038b51088b41048915ec776703",
        offset: 6,
        bytes: "8b41048b5108",
    },
    BytePatch {
        name: "Samurai Shodown EoD file worker idle pass",
        pattern: "8b511c4883f8058915d87767037743",
        offset: 13,
        bytes: "77a0",
    },
    // KOF XIII owner settings defaults (0x43faf0, run once before the saved settings are read
    // over them): the language (0x77503c, read by Lua's OwnerSettingLanguage; 0 Japanese,
    // 1 English(US)) defaults to English instead of Japanese. The two zero stores at 0x43fb01
    // (language, and 0x775040, still zero from the image's BSS) become mov [0x77503c], ecx
    // (ecx = 1 there) and nops. A language saved in the test menu still wins.
    BytePatch {
        name: "KOF XIII default language English",
        pattern: "33c0b901000000a236507700a237507700a33c507700a340507700",
        offset: 0x11,
        bytes: "890d3c50770090909090",
    },
];

fn hex(s: &str) -> Vec<u8> {
    (0..s.len() / 2).map(|i| u8::from_str_radix(&s[i * 2..i * 2 + 2], 16).unwrap()).collect()
}

/// Applies the built-in byte patches to the image; returns how many.
pub fn apply_byte_patches(img: &mut Image, natives: bool) -> i32 {
    if !natives {
        return 0;
    }
    let mut n = 0;
    for p in PATCHES {
        let want = hex(p.pattern);
        let bytes = hex(p.bytes);
        for si in 0..img.sections.len() {
            let (start, end, exec) = (img.sections[si].start, img.sections[si].end, img.sections[si].exec);
            if !exec {
                continue;
            }
            let mut va = start;
            while va as usize + want.len() <= end as usize {
                let o = (va - img.base) as usize;
                if img.mem[o..o + want.len()] == want[..] {
                    let at = o + p.offset as usize;
                    img.mem[at..at + bytes.len()].copy_from_slice(&bytes);
                    eprintln!("patched {} at 0x{:x}", p.name, va + p.offset);
                    n += 1;
                }
                va += 1;
            }
        }
    }
    n
}

fn match_hex(img: &Image, va: u32, h: &str) -> bool {
    let want = hex(h);
    img.avail(va) >= want.len() && (0..want.len()).all(|i| img.u8(va.wrapping_add(i as u32)) == want[i])
}

/// the native body for a recognised routine at `entry`, or "" if none matches
fn native_body(img: &Image, entry: u32) -> String {
    for s in NATIVE_SIGS {
        if !s.bytes.iter().all(|&(off, h)| match_hex(img, entry.wrapping_add(off), h)) {
            continue;
        }
        let args: String = s.args.iter().map(|&off| format!(", 0x{:x}u", img.u32(entry.wrapping_add(off)))).collect();
        return format!(
            "void f_{:08x}(X2Cpu *c) {{ /* {}: native */\n  X2_ENTER(0x{:x}u);\n  {}(c{});\n}}\n",
            entry, s.name, entry, s.call, args
        );
    }
    String::new()
}

impl<'a> Lifter<'a> {
    pub fn new(img: &'a Image, disc: &'a Discovery<'a>) -> Self {
        Lifter {
            img,
            disc,
            cs: Cs::new(),
            cur_addr: Cell::new(0),
            natives: true,
            unsupported: BTreeMap::new(),
            flag_exporters: BTreeSet::new(),
            flag_importers: BTreeSet::new(),
        }
    }

    fn decode(&self, va: u32) -> Option<Insn<'_>> {
        self.cs.disasm(self.img.code(va), va)
    }

    // ------------------------------------------------------------------ operands
    pub fn rn(&self, reg: u32) -> String {
        self.cs.reg_name(reg)
    }

    pub fn ea(&self, op: &Op, with_seg: bool) -> R<String> {
        let m = op.mem();
        let mut parts: Vec<String> = Vec::new();
        let r32 = |r: u32| -> R<String> {
            let n = self.rn(r);
            if !is_r32(&n) {
                return unsup(format!("addr reg {n}"));
            }
            Ok(n)
        };
        if m.base != 0 {
            parts.push(r32(m.base)?);
        }
        if m.index != 0 {
            parts.push(if m.scale == 1 { r32(m.index)? } else { format!("{}*{}", r32(m.index)?, m.scale) });
        }
        let disp = m.disp as u32;
        if disp != 0 || parts.is_empty() {
            parts.push(format!("0x{disp:x}u"));
        }
        let mut e = parts.join("+");
        if with_seg && m.segment == REG_FS {
            e = format!("c->fs_base+{e}");
        }
        if with_seg && m.segment == REG_GS {
            return unsup("gs segment");
        }
        Ok(format!("(u32)({e})"))
    }

    pub fn rd(&self, op: &Op, size: i32) -> R<String> {
        let size = if size == 0 { op.size() } else { size };
        if op.is_reg() {
            let n = self.rn(op.reg());
            if is_r32(&n) {
                return Ok(n);
            }
            if let Some(r) = r16(&n) {
                return Ok(format!("(u16){r}"));
            }
            if let Some(r) = r8l(&n) {
                return Ok(format!("(u8){r}"));
            }
            if let Some(r) = r8h(&n) {
                return Ok(format!("(u8)({r}>>8)"));
            }
            return unsup(format!("reg {n}"));
        }
        if op.is_imm() {
            return Ok(format!("0x{:x}u", op.imm() as u64 & mask(size)));
        }
        if op.is_mem() {
            return Ok(format!("RD{}({})", size * 8, self.ea(op, true)?));
        }
        unsup("operand")
    }

    pub fn wr(&self, op: &Op, val: &str) -> R<String> {
        if op.is_reg() {
            let n = self.rn(op.reg());
            if is_r32(&n) {
                return Ok(format!("{n}=(u32)({val});"));
            }
            if let Some(r) = r16(&n) {
                return Ok(format!("SET16({r},{val});"));
            }
            if let Some(r) = r8l(&n) {
                return Ok(format!("SET8L({r},{val});"));
            }
            if let Some(r) = r8h(&n) {
                return Ok(format!("SET8H({r},{val});"));
            }
            return unsup(format!("reg {n}"));
        }
        if op.is_mem() {
            return Ok(format!("WR{}({},{});", op.size() * 8, self.ea(op, true)?, val));
        }
        unsup("dst operand")
    }

    fn is_setjmp3(&self, va: u32) -> bool {
        self.img.bytes(va).starts_with(&SETJMP3)
    }

    fn branch_to(&self, t: u32, fun: &Function) -> String {
        if fun.blocks.contains_key(&t) {
            // loop back-edge: give the runtime a chance to yield (GIL) and keep
            // spin-wait loops from being optimized into a single load
            if t <= self.cur_addr.get() {
                return format!("X2_YIELD(); goto L_{t:08x};");
            }
            return format!("goto L_{t:08x};");
        }
        if self.disc.funcs.contains_key(&t) {
            let f = if self.flag_importers.contains(&t) { "SPILLF(); " } else { "" };
            return format!("{f}{SPILL} f_{t:08x}(c); return;");
        }
        format!("{SPILL} x2_dispatch_jmp(c,0x{t:x}u); return;")
    }

    pub fn analyze_flag_exports(&mut self) {
        let disc = self.disc;
        // "F exports flags => T exports flags": F ends in "call T; ...; ret" with no
        // flag writes in between, or tail-jumps to T
        let mut passes: Vec<(u32, u32)> = Vec::new();
        for (&entry, fun) in &disc.funcs {
            let mut insns: BTreeMap<u32, &DInsn> = BTreeMap::new();
            for b in fun.blocks.values() {
                for i in &b.insns {
                    insns.insert(i.addr, i);
                }
            }
            for (&va, ins) in &insns {
                if ins.kind == Kind::Jmp
                    && disc.funcs.contains_key(&ins.target)
                    && !fun.blocks.contains_key(&ins.target)
                {
                    passes.push((entry, ins.target));
                    continue;
                }
                if ins.kind != Kind::Call {
                    continue;
                }
                let t = ins.target;
                let mut p = va.wrapping_add(ins.size as u32);
                if t == p || !disc.funcs.contains_key(&t) {
                    continue;
                }
                let mut written = 0u32;
                for _ in 0..32 {
                    let Some(j) = insns.get(&p) else { break };
                    if j.kind == Kind::Ret {
                        passes.push((entry, t));
                        break;
                    }
                    let Some(d) = self.decode(p) else { break };
                    let u = flag_use(&d);
                    if u.test & !written != 0 {
                        self.flag_exporters.insert(t);
                        break;
                    }
                    written |= u.write;
                    if written == F_ALL || (j.kind != Kind::Seq && j.kind != Kind::Jcc) {
                        break;
                    }
                    p = p.wrapping_add(j.size as u32);
                }
            }
        }
        let mut changed = true;
        while changed {
            changed = false;
            for &(f, t) in &passes {
                if self.flag_exporters.contains(&f) && self.flag_exporters.insert(t) {
                    changed = true;
                }
            }
        }

        // Flag importers: functions that test a flag before writing one, from their
        // entry on (MSVC /RTC's _RTC_CheckEsp is "cmp esi, esp; call it; ... jne").
        // Their direct call sites spill the flags and they reload them at entry.
        for (&entry, fun) in &disc.funcs {
            let mut insns: BTreeMap<u32, &DInsn> = BTreeMap::new();
            for b in fun.blocks.values() {
                for i in &b.insns {
                    insns.insert(i.addr, i);
                }
            }
            let mut written = 0u32;
            let mut p = entry;
            while let Some(j) = insns.get(&p) {
                let Some(d) = self.decode(p) else { break };
                let u = flag_use(&d);
                if u.test & !written != 0 {
                    self.flag_importers.insert(entry);
                    break;
                }
                written |= u.write;
                if written == F_ALL || j.kind != Kind::Seq {
                    break;
                }
                p = p.wrapping_add(j.size as u32);
            }
        }
    }

    /// Returns the C definition of the function.
    pub fn lift_function(&mut self, fun: &Function) -> String {
        if self.natives {
            let n = native_body(self.img, fun.entry);
            if !n.is_empty() {
                eprintln!("native replacement at 0x{:x}", fun.entry);
                return n;
            }
        }
        let mut insns: BTreeMap<u32, &DInsn> = BTreeMap::new();
        let mut tables: BTreeMap<u32, &Vec<u32>> = BTreeMap::new();
        let mut labels: BTreeSet<u32> = BTreeSet::new();
        labels.insert(fun.entry);
        for (&s, b) in &fun.blocks {
            labels.insert(s);
            for i in &b.insns {
                insns.insert(i.addr, i);
            }
            if !b.table.is_empty() {
                tables.insert(b.insns.last().unwrap().addr, &b.table);
            }
        }
        let mut body: Vec<(u32, Out)> = Vec::with_capacity(insns.len());
        for (&va, ins) in &insns {
            let o = match self.lift(ins, fun, tables.get(&va).copied()) {
                Ok(o) => o,
                Err(Unsupported(why)) => {
                    // describe the instruction for the report and the runtime message
                    let text = match self.decode(va) {
                        Some(d) => format!("{} {}", d.mnemonic(), d.op_str()),
                        None => "?".to_string(),
                    };
                    let key = format!("{} ({})", text.split(' ').next().unwrap(), why);
                    *self.unsupported.entry(key).or_insert(0) += 1;
                    Out { lines: vec![format!("{SPILL} x2_unimpl(c,0x{va:x}u,\"{text}\"); return;")], falls: false }
                }
            };
            body.push((va, o));
        }
        // fallthrough targets that are not the next emitted instruction need labels
        for k in 0..body.len() {
            if !body[k].1.falls {
                continue;
            }
            let nxt = body[k].0.wrapping_add(insns[&body[k].0].size as u32);
            if k + 1 >= body.len() || body[k + 1].0 != nxt {
                labels.insert(nxt);
            }
        }

        let mut s = format!("void f_{:08x}(X2Cpu *c) {{\n  X2_ENTER(0x{:x}u);\n  LOCALS();\n", fun.entry, fun.entry);
        if self.flag_importers.contains(&fun.entry) {
            s += "  RELOADF();\n";
        }
        if body.is_empty() || body[0].0 != fun.entry {
            s += &format!("  goto L_{:08x};\n", fun.entry);
        }
        for k in 0..body.len() {
            let (va, ref o) = body[k];
            if labels.contains(&va) {
                s += &format!("L_{va:08x}:;\n");
            }
            for l in &o.lines {
                s += "  ";
                s += &stack_plain(l);
                s += "\n";
            }
            if o.falls {
                let nxt = va.wrapping_add(insns[&va].size as u32);
                if k + 1 >= body.len() || body[k + 1].0 != nxt {
                    s += &format!("  goto L_{nxt:08x};\n");
                }
            }
        }
        // labels that no emitted instruction defines (fallthrough into undecoded bytes)
        for &l in &labels {
            if !insns.contains_key(&l) {
                s += &format!("L_{l:08x}:; {SPILL} x2_dispatch_jmp(c,0x{l:x}u); return;\n");
            }
        }
        s += "}\n";
        s
    }

    // ------------------------------------------------------------------- lifting
    fn lift(&self, ins: &DInsn, fun: &Function, table: Option<&Vec<u32>>) -> R<Out> {
        let mut o = Out::new();
        self.cur_addr.set(ins.addr);
        let nxt = ins.addr.wrapping_add(ins.size as u32);
        if ins.kind == Kind::Trap {
            o.lines = vec![format!("{SPILL} x2_trap(c,0x{:x}u,\"trap\"); return;", ins.addr)];
            o.falls = false;
            return Ok(o);
        }
        let Some(d) = self.decode(ins.addr) else { return unsup("decode") };
        let x = d.ops();
        let m = d.mnemonic();

        match ins.kind {
            Kind::Ret => {
                let pop = if d.op_count() > 0 { x[0].imm() } else { 0 };
                let f = if self.flag_exporters.contains(&fun.entry) { "SPILLF(); " } else { "" };
                o.lines = vec![format!("esp+={}; {f}{SPILL} return;", 4 + pop)];
                o.falls = false;
                Ok(o)
            }
            Kind::Jmp => {
                o.lines = vec![self.branch_to(ins.target, fun)];
                o.falls = false;
                Ok(o)
            }
            Kind::Jcc => {
                let br = self.branch_to(ins.target, fun);
                o.lines = vec![match m.as_str() {
                    "jecxz" => format!("if (ecx==0) {{ {br} }}"),
                    "jcxz" => format!("if ((u16)ecx==0) {{ {br} }}"),
                    "loop" => format!("ecx--; if (ecx!=0) {{ {br} }}"),
                    "loope" => format!("ecx--; if (ecx!=0&&zf) {{ {br} }}"),
                    "loopne" => format!("ecx--; if (ecx!=0&&!zf) {{ {br} }}"),
                    _ => match cond(&m[1..]) {
                        Some(c) => format!("if ({c}) {{ {br} }}"),
                        None => return unsup(format!("jcc {m}")),
                    },
                }];
                Ok(o)
            }
            Kind::Call => {
                let push = format!("esp-=4; WR32(esp,0x{nxt:x}u);");
                let t = ins.target;
                if t == nxt {
                    // call $+5 get-PC idiom
                    o.lines = vec![push];
                    return Ok(o);
                }
                if self.disc.funcs.contains_key(&t) && self.is_setjmp3(t) {
                    // a host setjmp in this frame too: a guest longjmp to nxt resumes after the call
                    // (X2_SETJMP in recomp.h), with the registers the guest longjmp restored
                    o.lines = vec![
                        push,
                        format!("if (X2_SETJMP(x2_sj_slot(c,0x{nxt:x}u,esp))) {{ {RELOAD} goto L_{nxt:08x}_sj; }}"),
                        format!("{SPILL} f_{t:08x}(c); {RELOAD}"),
                        format!("L_{nxt:08x}_sj:;"),
                    ];
                    return Ok(o);
                }
                if self.disc.funcs.contains_key(&t) {
                    let fi = if self.flag_importers.contains(&t) { "SPILLF(); " } else { "" };
                    let fe = if self.flag_exporters.contains(&t) { " RELOADF();" } else { "" };
                    o.lines = vec![push, format!("{fi}{SPILL} f_{t:08x}(c); {RELOAD}{fe}")];
                } else {
                    o.lines = vec![push, format!("{SPILL} x2_dispatch_call(c,0x{t:x}u); {RELOAD}")];
                }
                Ok(o)
            }
            Kind::ICall => {
                o.lines = vec![format!(
                    "{{ u32 t={}; esp-=4; WR32(esp,0x{nxt:x}u); {SPILL} X2_ICALL(c,t); {RELOAD} }}",
                    self.rd(&x[0], 4)?
                )];
                if self.disc.is_noreturn_call(ins) {
                    o.lines.push("return;".into());
                    o.falls = false;
                }
                Ok(o)
            }
            Kind::IJmp => {
                let t = self.rd(&x[0], 4)?;
                if let Some(table) = table {
                    let uniq: BTreeSet<u32> = table.iter().copied().collect();
                    let cases: String = uniq.iter().map(|tt| format!("case 0x{tt:x}u: goto L_{tt:08x}; ")).collect();
                    o.lines = vec![format!(
                        "{{ u32 t={t}; switch (t) {{ {cases}default: {SPILL} x2_dispatch_jmp(c,t); return; }} }}"
                    )];
                } else if ins.mem.valid && ins.mem.index != 0 && fun.blocks.len() > 1 {
                    // Unresolved indexed jump (e.g. negative index into a neighbouring
                    // table): any target that is a known block of this function is
                    // reached directly; everything else goes to the dispatcher.
                    let cases: String = fun
                        .blocks
                        .keys()
                        .filter(|&&s| s != fun.entry)
                        .map(|s| format!("case 0x{s:x}u: goto L_{s:08x}; "))
                        .collect();
                    o.lines = vec![format!(
                        "{{ u32 t={t}; switch (t) {{ {cases}default: {SPILL} x2_dispatch_jmp(c,t); return; }} }}"
                    )];
                } else {
                    o.lines = vec![format!("{{ u32 t={t}; {SPILL} x2_dispatch_jmp(c,t); return; }}")];
                }
                o.falls = false;
                Ok(o)
            }
            _ => self.lift_seq(&d, ins),
        }
    }

    /// Lifts one non-control-flow instruction to C statements (for lifter tests):
    /// the lines and the instruction's text, or None for control flow, unsupported
    /// instructions and runtime services.
    pub fn lift_single(&self, addr: u32) -> Option<(Vec<String>, String)> {
        let ins = self.disc.decode(addr);
        if ins.kind != Kind::Seq {
            return None;
        }
        let d = self.decode(addr)?;
        let text = format!("{} {}", d.mnemonic(), d.op_str());
        let o = self.lift_seq(&d, &ins).ok()?;
        const ALLOWED: &[&str] = &[
            "x2_fist",
            "x2_frnd",
            "x2_cvt",
            "x2_ld80",
            "x2_st80",
            "x2_punpck",
            "x2_packssdw",
            "x2_pmovmskb",
            "x2_fxam",
            "x2_memmove",
            "x2_memset",
        ];
        for l in &o.lines {
            if l.contains("x2_") && !ALLOWED.iter().any(|a| l.contains(a)) {
                return None; // runtime services (cpuid, traps, env) are out of scope
            }
        }
        Some((o.lines, text))
    }

    fn lift_seq(&self, d: &Insn, ins: &DInsn) -> R<Out> {
        let mut o = Out::new();
        let b = |i: usize| self.img.u8(ins.addr.wrapping_add(i as u32));
        let mut opi = 0usize;
        while opi < 15 {
            let p = b(opi);
            // 0x9B is `wait`, its own insn
            if matches!(p, 0x26 | 0x2E | 0x36 | 0x3E | 0x64 | 0x65 | 0x66 | 0x67 | 0xF0 | 0xF2 | 0xF3) {
                opi += 1;
            } else {
                break;
            }
        }
        if (0xD8..=0xDF).contains(&b(opi)) {
            o.lines = self.lift_x87(d, b(opi), b(opi + 1))?;
            return Ok(o);
        }
        let m = d.mnemonic();
        if self.lift_int(&m, d, &mut o.lines)?
            || self.lift_string(&m, d, &mut o.lines)?
            || self.lift_vec(&m, d, &mut o.lines)?
        {
            return Ok(o);
        }
        unsup("no handler")
    }

    // ------------------------------------------------------------------- integer
    fn lift_int(&self, m: &str, d: &Insn, l: &mut Vec<String>) -> R<bool> {
        let o = d.ops();
        let nops = d.op_count();
        let va = d.address() as u32;
        let trap = |why: &str| format!("{SPILL} x2_trap(c,0x{va:x}u,\"{why}\"); {RELOAD}");
        let imm_or = |op: &Op, sz: i32| -> R<String> {
            if op.is_imm() {
                Ok(format!("0x{:x}u", op.imm() as u64 & mask(sz)))
            } else {
                self.rd(op, sz)
            }
        };
        let is_segreg = |op: &Op| -> bool {
            if !op.is_reg() {
                return false;
            }
            let n = self.rn(op.reg());
            matches!(n.as_str(), "es" | "cs" | "ss" | "ds" | "fs" | "gs") || n.starts_with("cr") || n.starts_with("dr")
        };
        let mut push = |s: String| {
            l.push(s);
            Ok(true)
        };

        if matches!(
            m,
            "nop"
                | "pause"
                | "wait"
                | "fwait"
                | "emms"
                | "prefetchnta"
                | "prefetcht0"
                | "prefetcht1"
                | "prefetcht2"
                | "lfence"
                | "sfence"
                | "mfence"
        ) {
            return Ok(true);
        }
        // Flat Win32 selectors, as seen by user-mode code on 32-bit Windows.
        let selector = |op: &Op| -> R<String> {
            let n = self.rn(op.reg());
            Ok(match n.as_str() {
                "cs" => "0x1bu",
                "fs" => "0x3bu",
                "gs" => "0u",
                "es" | "ss" | "ds" => "0x23u",
                _ => return unsup("ctrl/debug reg"),
            }
            .to_string())
        };
        if m == "mov" {
            if is_segreg(&o[0]) {
                return unsup("segment load");
            }
            if is_segreg(&o[1]) {
                let v = self.wr(&o[0], &selector(&o[1])?)?;
                return push(v);
            }
            let v = self.wr(&o[0], &imm_or(&o[1], o[0].size())?)?;
            return push(v);
        }
        if m == "movzx" {
            let v = self.wr(&o[0], &self.rd(&o[1], 0)?)?;
            return push(v);
        }
        if m == "movsx" {
            let s = o[1].size();
            let v = format!("({})({})({}){}", ut(o[0].size()), sty(s), ut(s), self.rd(&o[1], 0)?);
            let v = self.wr(&o[0], &v)?;
            return push(v);
        }
        if m == "lea" {
            let v = self.wr(&o[0], &self.ea(&o[1], false)?)?;
            return push(v);
        }
        if m == "push" {
            if is_segreg(&o[0]) {
                let v = format!("esp-=4; WR32(esp,{});", selector(&o[0])?);
                return push(v);
            }
            let sz = if o[0].is_imm() {
                4
            } else if o[0].size() != 0 {
                o[0].size()
            } else {
                4
            };
            let v = if o[0].is_imm() { format!("0x{:x}u", o[0].imm() as u32) } else { self.rd(&o[0], sz)? };
            return push(format!("{{ u32 v=(u32){v}; esp-={sz}; WR{}(esp,v); }}", sz * 8));
        }
        if m == "pop" {
            if is_segreg(&o[0]) {
                return unsup("pop segreg");
            }
            let sz = o[0].size();
            let v = format!("{{ u32 v=RD{}(esp); esp+={sz}; {} }}", sz * 8, self.wr(&o[0], "v")?);
            return push(v);
        }
        if m == "pushal" {
            return push(
                "{ u32 t=esp; esp-=32; WR32(esp+28,eax); WR32(esp+24,ecx); WR32(esp+20,edx); WR32(esp+16,ebx); \
                 WR32(esp+12,t); WR32(esp+8,ebp); WR32(esp+4,esi); WR32(esp,edi); }"
                    .into(),
            );
        }
        if m == "popal" {
            return push(
                "edi=RD32(esp); esi=RD32(esp+4); ebp=RD32(esp+8); ebx=RD32(esp+16); edx=RD32(esp+20); \
                 ecx=RD32(esp+24); eax=RD32(esp+28); esp+=32;"
                    .into(),
            );
        }
        if m == "pushfd" {
            return push("esp-=4; WR32(esp,GET_EFLAGS());".into());
        }
        if m == "popfd" {
            return push("SET_EFLAGS(RD32(esp)); esp+=4;".into());
        }
        /* 66-prefixed forms move 16 bits (KOF MI Regulation A's CPUID probe mixes
         * them with 32-bit push / pop; the stack follows the real byte counts) */
        if m == "pushf" {
            return push("esp-=2; WR16(esp,(u16)GET_EFLAGS());".into());
        }
        if m == "popf" {
            return push("SET_EFLAGS((GET_EFLAGS() & 0xFFFF0000u) | RD16(esp)); esp+=2;".into());
        }
        if m == "lahf" {
            return push("SET8H(eax,GET_EFLAGS());".into());
        }
        if m == "sahf" {
            return push(
                "{ u32 f=(eax>>8)&0xFF; cf=f&1; pfb=(f&4)?0:1; af=(f>>4)&1; zf=(f>>6)&1; sf=(f>>7)&1; }".into(),
            );
        }
        match m {
            "clc" => return push("cf=0;".into()),
            "stc" => return push("cf=1;".into()),
            "cmc" => return push("cf^=1;".into()),
            "cld" => return push("df=0;".into()),
            "std" => return push("df=1;".into()),
            _ => {}
        }

        // two-operand ALU
        if matches!(m, "add" | "sub" | "adc" | "sbb" | "and" | "or" | "xor" | "cmp" | "test") {
            let sz = o[0].size();
            let bits = sz * 8;
            let t = ut(sz);
            let write = m != "cmp" && m != "test";
            if (m == "xor" || m == "sub") && o[0].is_reg() && o[1].is_reg() && o[0].reg() == o[1].reg() {
                let v = format!("cf=0; of=0; zf=1; sf=0; pfb=0; af=0; {}", self.wr(&o[0], "0")?);
                return push(v);
            }
            let mut s = format!("{{ {t} a={}, b={}, r; ", self.rd(&o[0], 0)?, imm_or(&o[1], sz)?);
            match m {
                "add" => s += &format!("r=({t})(a+b); FL_ADD({bits},a,b,r); "),
                "sub" | "cmp" => s += &format!("r=({t})(a-b); FL_SUB({bits},a,b,r); "),
                "adc" => s += &format!("u64 w=(u64)a+b+cf; r=({t})w; FL_ADD({bits},a,b,r); cf=(u32)(w>>{bits})&1; "),
                "sbb" => s += &format!("u64 w=(u64)a-b-cf; r=({t})w; FL_SUB({bits},a,b,r); cf=(u32)(w>>{bits})&1; "),
                _ => {
                    let sym = match m {
                        "and" | "test" => "&",
                        "or" => "|",
                        _ => "^",
                    };
                    s += &format!("r=({t})(a{sym}b); FL_LOGIC({bits},r); ");
                }
            }
            if write {
                s += &self.wr(&o[0], "r")?;
                s += " ";
            }
            return push(s + "}");
        }
        if m == "inc" || m == "dec" {
            let sz = o[0].size();
            let t = ut(sz);
            let (sym, fl) = if m == "inc" { ("+", "ADD") } else { ("-", "SUB") };
            let v = format!(
                "{{ {t} a={}, b=1, r=({t})(a{sym}1); u32 c0=cf; FL_{fl}({},a,b,r); cf=c0; {} }}",
                self.rd(&o[0], 0)?,
                sz * 8,
                self.wr(&o[0], "r")?
            );
            return push(v);
        }
        if m == "neg" {
            let sz = o[0].size();
            let t = ut(sz);
            let v = format!(
                "{{ {t} a=0, b={}, r=({t})(0-b); FL_SUB({},a,b,r); {} }}",
                self.rd(&o[0], 0)?,
                sz * 8,
                self.wr(&o[0], "r")?
            );
            return push(v);
        }
        if m == "not" {
            let v = self.wr(&o[0], &format!("({})~{}", ut(o[0].size()), self.rd(&o[0], 0)?))?;
            return push(v);
        }

        let count = || -> String {
            if nops < 2 {
                return "1".into();
            }
            if o[1].is_imm() {
                return (o[1].imm() & 31).to_string();
            }
            "(ecx&31)".into()
        };
        if matches!(m, "shl" | "sal" | "shr" | "sar") {
            let sz = o[0].size();
            let bits = sz * 8;
            let t = ut(sz);
            let n = count();
            if n == "0" {
                return Ok(true);
            }
            let body = if m == "shl" || m == "sal" {
                format!("r=({t})((u64)a<<n); cf=(u32)(((u64)a<<n)>>{bits})&1; of=((r>>{})&1)^cf;", bits - 1)
            } else if m == "shr" {
                format!("r=({t})((u64)a>>n); cf=(u32)((u64)a>>(n-1))&1; of=(a>>{})&1;", bits - 1)
            } else {
                let (s, b1) = (sty(sz), bits - 1);
                format!("r=({t})((s64)({s})a>>(n>{b1}?{b1}:n)); cf=(u32)((s64)({s})a>>(n-1>{b1}?{b1}:n-1))&1; of=0;")
            };
            let v = format!(
                "{{ {t} a={}, r; u32 n={n}; if (n) {{ {body} zf=r==0; sf=(r>>{})&1; pfb=(u8)r; {} }} }}",
                self.rd(&o[0], 0)?,
                bits - 1,
                self.wr(&o[0], "r")?
            );
            return push(v);
        }
        if matches!(m, "rol" | "ror" | "rcr" | "rcl") {
            let sz = o[0].size();
            let bits = sz * 8;
            let t = ut(sz);
            let (b1, b2) = (bits - 1, bits - 2);
            let body = match m {
                "rol" => format!("n%={bits}; r=n?({t})((a<<n)|(a>>({bits}-n))):a; cf=r&1; of=((r>>{b1})&1)^cf;"),
                "ror" => format!(
                    "n%={bits}; r=n?({t})((a>>n)|(a<<({bits}-n))):a; cf=(r>>{b1})&1; of=((r>>{b1})^(r>>{b2}))&1;"
                ),
                "rcr" => format!(
                    "r=a; while (n--) {{ u32 lo=r&1; r=({t})((r>>1)|((u64)cf<<{b1})); cf=lo; }} of=((r>>{b1})^(r>>{b2}))&1;"
                ),
                _ => format!("r=a; while (n--) {{ u32 hi=(r>>{b1})&1; r=({t})((r<<1)|cf); cf=hi; }} of=((r>>{b1})&1)^cf;"),
            };
            let v = format!(
                "{{ {t} a={}, r; u32 n={}; if (n) {{ {body} {} }} }}",
                self.rd(&o[0], 0)?,
                count(),
                self.wr(&o[0], "r")?
            );
            return push(v);
        }
        if m == "shld" || m == "shrd" {
            if o[0].size() != 4 {
                return unsup("16-bit shld/shrd");
            }
            let n = if o[2].is_imm() { (o[2].imm() & 31).to_string() } else { "(ecx&31)".into() };
            let body = if m == "shld" {
                "r=(a<<n)|(b>>(32-n)); u32 c1=(a>>(32-n))&1;"
            } else {
                "r=(a>>n)|(b<<(32-n)); u32 c1=(a>>(n-1))&1;"
            };
            let v = format!(
                "{{ u32 a={}, b={}, r; u32 n={n}; if (n) {{ {body} FL_LOGIC(32,r); cf=c1; {} }} }}",
                self.rd(&o[0], 0)?,
                self.rd(&o[1], 0)?,
                self.wr(&o[0], "r")?
            );
            return push(v);
        }
        if m == "imul" {
            if nops == 1 {
                let sz = o[0].size();
                let a = self.rd(&o[0], 0)?;
                return push(if sz == 4 {
                    format!("{{ s64 r=(s64)(s32)eax*(s32){a}; eax=(u32)r; edx=(u32)((u64)r>>32); cf=of=(r!=(s32)r); }}")
                } else if sz == 2 {
                    format!(
                        "{{ s32 r=(s32)(s16)eax*(s16){a}; SET16(eax,r); SET16(edx,(u32)r>>16); cf=of=(r!=(s16)r); }}"
                    )
                } else {
                    format!("{{ s16 r=(s16)(s8)eax*(s8){a}; SET16(eax,r); cf=of=(r!=(s8)r); }}")
                });
            }
            let sz = o[0].size();
            let (sa, sb) = if nops == 3 { (&o[1], &o[2]) } else { (&o[0], &o[1]) };
            let s = sty(sz);
            let (a, b) = (self.rd(sa, 0)?, imm_or(sb, sz)?);
            let w = self.wr(&o[0], &format!("({})r", ut(sz)))?;
            return push(format!(
                "{{ s64 r=(s64)({s}){a}*({s}){b}; cf=of=(r!=({s})r); zf=({s})r==0; sf=({s})r<0; pfb=(u8)r; {w} }}"
            ));
        }
        if m == "mul" {
            let sz = o[0].size();
            let a = self.rd(&o[0], 0)?;
            return push(if sz == 4 {
                format!("{{ u64 r=(u64)eax*{a}; eax=(u32)r; edx=(u32)(r>>32); cf=of=(edx!=0); }}")
            } else if sz == 2 {
                format!("{{ u32 r=(u32)(u16)eax*{a}; SET16(eax,r); SET16(edx,r>>16); cf=of=((r>>16)!=0); }}")
            } else {
                format!("{{ u32 r=(u32)(u8)eax*{a}; SET16(eax,r); cf=of=((r>>8)!=0); }}")
            });
        }
        if m == "div" || m == "idiv" {
            let sz = o[0].size();
            let z = format!("if (!b) {{ {} }}", trap("divide by zero"));
            let b = self.rd(&o[0], 0)?;
            return push(if m == "div" {
                if sz == 4 {
                    format!("{{ u32 b={b}; {z} u64 a=((u64)edx<<32)|eax; eax=(u32)(a/b); edx=(u32)(a%b); }}")
                } else if sz == 2 {
                    format!(
                        "{{ u32 b={b}; {z} u32 a=((edx&0xffff)<<16)|(eax&0xffff); SET16(eax,a/b); SET16(edx,a%b); }}"
                    )
                } else {
                    format!("{{ u32 b={b}; {z} u32 a=eax&0xffff; SET8L(eax,a/b); SET8H(eax,a%b); }}")
                }
            } else if sz == 4 {
                format!("{{ s32 b=(s32){b}; {z} s64 a=(s64)(((u64)edx<<32)|eax); eax=(u32)(s32)(a/b); edx=(u32)(s32)(a%b); }}")
            } else if sz == 2 {
                format!(
                    "{{ s32 b=(s16){b}; {z} s32 a=(s32)(((edx&0xffff)<<16)|(eax&0xffff)); SET16(eax,a/b); SET16(edx,a%b); }}"
                )
            } else {
                format!("{{ s32 b=(s8){b}; {z} s32 a=(s16)eax; SET8L(eax,a/b); SET8H(eax,a%b); }}")
            });
        }
        match m {
            "cdq" => return push("edx=(u32)((s32)eax>>31);".into()),
            "cwde" => return push("eax=(u32)(s32)(s16)eax;".into()),
            "cbw" => return push("SET16(eax,(s16)(s8)eax);".into()),
            "cwd" => return push("SET16(edx,((s16)eax<0)?0xffff:0);".into()),
            _ => {}
        }
        if m == "xchg" {
            let v = format!(
                "{{ u32 t={}; {} {} }}",
                self.rd(&o[0], 0)?,
                self.wr(&o[0], &self.rd(&o[1], 0)?)?,
                self.wr(&o[1], "t")?
            );
            return push(v);
        }
        if m == "cmpxchg" {
            let sz = o[0].size();
            let t = ut(sz);
            let acc = match sz {
                4 => "eax",
                2 => "(u16)eax",
                _ => "(u8)eax",
            };
            let wacc = match sz {
                4 => "eax=v;",
                2 => "SET16(eax,v);",
                _ => "SET8L(eax,v);",
            };
            let v = format!(
                "{{ {t} a={acc}, b={}, r=({t})(a-b); FL_SUB({},a,b,r); if (zf) {{ {} }} else {{ {t} v=b; {wacc} }} }}",
                self.rd(&o[0], 0)?,
                sz * 8,
                self.wr(&o[0], &self.rd(&o[1], 0)?)?
            );
            return push(v);
        }
        if m == "xadd" {
            let sz = o[0].size();
            let t = ut(sz);
            let v = format!(
                "{{ {t} a={}, b={}, r=({t})(a+b); FL_ADD({},a,b,r); {} {} }}",
                self.rd(&o[0], 0)?,
                self.rd(&o[1], 0)?,
                sz * 8,
                self.wr(&o[1], "a")?,
                self.wr(&o[0], "r")?
            );
            return push(v);
        }
        if m == "leave" {
            return push("esp=ebp; ebp=RD32(esp); esp+=4;".into());
        }
        if m == "enter" {
            if o[1].imm() != 0 {
                return unsup("enter nesting");
            }
            return push(format!("esp-=4; WR32(esp,ebp); ebp=esp; esp-={};", o[0].imm()));
        }
        if matches!(m, "bt" | "bts" | "btr" | "btc") {
            let sz = o[0].size();
            if o[0].is_mem() && o[1].is_reg() {
                // bit-string addressing: the signed bit offset selects the dword
                let mut base = format!(
                    "{{ s32 bo=(s32){}; u32 p={}+(u32)((bo>>5)*4); u32 a=RD32(p); u32 n=(u32)bo&31; cf=(a>>n)&1; ",
                    self.rd(&o[1], 4)?,
                    self.ea(&o[0], true)?
                );
                match m {
                    "bts" => base += "WR32(p,a|(1u<<n)); ",
                    "btr" => base += "WR32(p,a&~(1u<<n)); ",
                    "btc" => base += "WR32(p,a^(1u<<n)); ",
                    _ => {}
                }
                return push(base + "}");
            }
            let t = ut(sz);
            let mut base =
                format!("{{ {t} a={}; u32 n={}&{}; cf=(a>>n)&1; ", self.rd(&o[0], 0)?, imm_or(&o[1], sz)?, sz * 8 - 1);
            match m {
                "bts" => base += &self.wr(&o[0], &format!("a|(({t})1<<n)"))?,
                "btr" => base += &self.wr(&o[0], &format!("a&~(({t})1<<n)"))?,
                "btc" => base += &self.wr(&o[0], &format!("a^(({t})1<<n)"))?,
                _ => {}
            }
            return push(base + " }");
        }
        if m == "bsf" || m == "bsr" {
            let s = self.rd(&o[1], 0)?;
            let w = self.wr(&o[0], if m == "bsf" { "__builtin_ctz(s)" } else { "31-__builtin_clz(s)" })?;
            return push(format!("{{ u32 s={s}; zf=s==0; if (s) {{ {w} }} }}"));
        }
        if m == "bswap" {
            let v = self.wr(&o[0], &format!("__builtin_bswap32({})", self.rd(&o[0], 0)?))?;
            return push(v);
        }
        match m {
            "xlatb" => return push("SET8L(eax,RD8(ebx+(u8)eax));".into()),
            "cpuid" => return push(format!("{SPILL} x2_cpuid(c); {RELOAD}")),
            "rdtsc" => return push(format!("{SPILL} x2_rdtsc(c); {RELOAD}")),
            _ => {}
        }
        if m == "stmxcsr" {
            let v = self.wr(&o[0], "c->mxcsr")?;
            return push(v);
        }
        if m == "ldmxcsr" {
            let v = format!("c->mxcsr={}; x2_mxcsr_changed(c);", self.rd(&o[0], 0)?);
            return push(v);
        }
        if m == "int3" {
            return push(trap("int3"));
        }
        if let Some(c) = m.strip_prefix("set").and_then(cond) {
            let v = self.wr(&o[0], &format!("({c})?1:0"))?;
            return push(v);
        }
        if let Some(c) = m.strip_prefix("cmov").and_then(cond) {
            let v = format!("if ({c}) {{ {} }}", self.wr(&o[0], &self.rd(&o[1], 0)?)?);
            return push(v);
        }
        Ok(false)
    }

    // --------------------------------------------------------------- string ops
    fn lift_string(&self, m: &str, d: &Insn, l: &mut Vec<String>) -> R<bool> {
        let x = d.ops();
        let nops = d.op_count();
        let (rep, base) = match m.find(' ') {
            Some(sp) => (&m[..sp], &m[sp + 1..]),
            None => ("", m),
        };
        let bb = base.as_bytes();
        let mut kind = "";
        for k in ["movs", "stos", "lods", "cmps", "scas"] {
            if bb.len() == 5 && base.starts_with(k) && b"bwd".contains(&bb[4]) {
                kind = k;
            }
        }
        if kind.is_empty() {
            return Ok(false);
        }
        for op in &x[..nops] {
            // movsd xmm form is SSE2, not a string op
            if op.is_reg() && self.rn(op.reg()).starts_with("xmm") {
                return Ok(false);
            }
        }
        let sz = match bb[4] {
            b'b' => 1,
            b'w' => 2,
            _ => 4,
        };
        let bits = sz * 8;
        let u = ut(sz);
        let step = format!("(df?-{sz}:{sz})");
        let acc = match sz {
            1 => "(u8)eax",
            2 => "(u16)eax",
            _ => "eax",
        };
        let wacc = match sz {
            1 => "SET8L(eax,v);",
            2 => "SET16(eax,v);",
            _ => "eax=v;",
        };
        let mut seg = "";
        for op in &x[..nops] {
            if op.is_mem() && op.mem().segment == REG_FS {
                seg = "c->fs_base+";
            }
        }
        let body = match kind {
            "movs" => format!("WR{bits}(edi,RD{bits}({seg}esi)); esi+={step}; edi+={step};"),
            "stos" => format!("WR{bits}(edi,{acc}); edi+={step};"),
            "lods" => format!("{{ {u} v=RD{bits}({seg}esi); {wacc} }} esi+={step};"),
            "cmps" => format!(
                "{{ {u} a=RD{bits}({seg}esi), b=RD{bits}(edi), r=({u})(a-b); FL_SUB({bits},a,b,r); }} esi+={step}; edi+={step};"
            ),
            _ => format!("{{ {u} a={acc}, b=RD{bits}(edi), r=({u})(a-b); FL_SUB({bits},a,b,r); }} edi+={step};"),
        };

        if rep.is_empty() {
            l.push(body);
        } else if rep == "rep" {
            if kind == "movs" && seg.is_empty() {
                l.push(format!(
                    "if (!df) {{ x2_memmove(edi,esi,ecx*{sz}); esi+=ecx*{sz}; edi+=ecx*{sz}; ecx=0; }} else while (ecx) {{ {body} ecx--; }}"
                ));
            } else if kind == "stos" {
                l.push(format!(
                    "if (!df) {{ x2_memset{bits}(edi,{acc},ecx); edi+=ecx*{sz}; ecx=0; }} else while (ecx) {{ {body} ecx--; }}"
                ));
            } else {
                l.push(format!("while (ecx) {{ {body} ecx--; }}"));
            }
        } else {
            let stop = if rep == "repe" || rep == "repz" { "!zf" } else { "zf" };
            l.push(format!("while (ecx) {{ {body} ecx--; if ({stop}) break; }}"));
        }
        Ok(true)
    }

    // ---------------------------------------------------------------------- x87
    fn lift_x87(&self, d: &Insn, op: u8, modrm: u8) -> R<Vec<String>> {
        const ARITH: [&str; 8] = ["add", "mul", "com", "comp", "sub", "subr", "div", "divr"];
        fn fop(k: &str, x: &str, y: &str) -> String {
            match k {
                "add" => format!("{x}+{y}"),
                "mul" => format!("{x}*{y}"),
                "sub" => format!("{x}-{y}"),
                "subr" => format!("{y}-{x}"),
                "div" => format!("{x}/{y}"),
                _ => format!("{y}/{x}"), // divr
            }
        }
        let one = |s: String| Ok(vec![s]);
        let lit = |s: &str| Ok(vec![s.to_string()]);
        let (md, reg, rm) = (modrm >> 6, ((modrm >> 3) & 7) as usize, modrm & 7);
        if md != 3 {
            let x = d.ops();
            let Some(memop) = x[..d.op_count()].iter().rev().find(|o| o.is_mem()) else {
                return unsup("x87 mem operand");
            };
            let a = self.ea(memop, true)?;
            if matches!(op, 0xD8 | 0xDC | 0xDA | 0xDE) {
                let src = match op {
                    0xD8 => format!("(f64)RDF32({a})"),
                    0xDC => format!("RDF64({a})"),
                    0xDA => format!("(f64)(s32)RD32({a})"),
                    _ => format!("(f64)(s16)RD16({a})"),
                };
                let k = ARITH[reg];
                if k == "com" {
                    return one(format!("FCOM(ST(0),{src});"));
                }
                if k == "comp" {
                    return one(format!("FCOM(ST(0),{src}); FPOP();"));
                }
                return one(format!("ST(0)={};", fop(k, "ST(0)", &src)));
            }
            return match (op as u32) << 4 | reg as u32 {
                0xD90 => one(format!("FPUSH((f64)RDF32({a}));")),
                0xD92 => one(format!("WRF32({a},(f32)ST(0));")),
                0xD93 => one(format!("WRF32({a},(f32)ST(0)); FPOP();")),
                0xD94 => one(format!("x2_fldenv(c,{a});")),
                0xD95 => one(format!("c->fcw=RD16({a});")),
                0xD96 => one(format!("x2_fnstenv(c,{a});")),
                0xD97 => one(format!("WR16({a},c->fcw);")),
                0xDB0 => one(format!("FPUSH((f64)(s32)RD32({a}));")),
                0xDB1 => one(format!("WR32({a},x2_fist32(c,ST(0),1)); FPOP();")),
                0xDB2 => one(format!("WR32({a},x2_fist32(c,ST(0),0));")),
                0xDB3 => one(format!("WR32({a},x2_fist32(c,ST(0),0)); FPOP();")),
                0xDB5 => one(format!("FPUSH(x2_ld80({a}));")),
                0xDB7 => one(format!("x2_st80({a},ST(0)); FPOP();")),
                0xDD0 => one(format!("FPUSH(RDF64({a}));")),
                0xDD1 => one(format!("WR64({a},x2_fist64(c,ST(0),1)); FPOP();")),
                0xDD2 => one(format!("WRF64({a},ST(0));")),
                0xDD3 => one(format!("WRF64({a},ST(0)); FPOP();")),
                0xDD4 => one(format!("x2_frstor(c,{a});")),
                0xDD6 => one(format!("x2_fnsave(c,{a});")),
                0xDD7 => one(format!("WR16({a},FSW());")),
                0xDF0 => one(format!("FPUSH((f64)(s16)RD16({a}));")),
                0xDF1 => one(format!("WR16({a},x2_fist16(c,ST(0),1)); FPOP();")),
                0xDF2 => one(format!("WR16({a},x2_fist16(c,ST(0),0));")),
                0xDF3 => one(format!("WR16({a},x2_fist16(c,ST(0),0)); FPOP();")),
                0xDF5 => one(format!("FPUSH((f64)(s64)RD64({a}));")),
                0xDF7 => one(format!("WR64({a},x2_fist64(c,ST(0),0)); FPOP();")),
                _ => unsup(format!("x87 mem {op:02x}/{reg}")),
            };
        }

        let si = format!("ST({rm})");
        let dc_kind = |r: usize| -> Option<&'static str> {
            match r {
                0 => Some("add"),
                1 => Some("mul"),
                4 => Some("subr"),
                5 => Some("sub"),
                6 => Some("divr"),
                7 => Some("div"),
                _ => None,
            }
        };
        match op {
            0xD8 => {
                let k = ARITH[reg];
                if k == "com" {
                    return one(format!("FCOM(ST(0),{si});"));
                }
                if k == "comp" {
                    return one(format!("FCOM(ST(0),{si}); FPOP();"));
                }
                return one(format!("ST(0)={};", fop(k, "ST(0)", &si)));
            }
            0xDC => {
                // st(i) = st(i) op st(0); sub/subr and div/divr swap vs D8
                if let Some(k) = dc_kind(reg) {
                    return one(format!("{si}={};", fop(k, &si, "ST(0)")));
                }
            }
            0xDE => {
                if modrm == 0xD9 {
                    return lit("FCOM(ST(0),ST(1)); FPOP(); FPOP();");
                }
                if let Some(k) = dc_kind(reg) {
                    return one(format!("{si}={}; FPOP();", fop(k, &si, "ST(0)")));
                }
            }
            0xD9 => {
                if reg == 0 {
                    return one(format!("{{ f64 v={si}; FPUSH(v); }}"));
                }
                if reg == 1 {
                    return one(format!("{{ f64 t=ST(0); ST(0)={si}; {si}=t; }}"));
                }
                let s = match modrm {
                    0xD0 => return Ok(vec![]),
                    0xE0 => "ST(0)=-ST(0);",
                    0xE1 => "ST(0)=fabs(ST(0));",
                    0xE4 => "FCOM(ST(0),0.0);",
                    0xE5 => "x2_fxam(c);",
                    0xE8 => "FPUSH(1.0);",
                    0xE9 => "FPUSH(3.321928094887362347870);",
                    0xEA => "FPUSH(1.442695040888963407360);",
                    0xEB => "FPUSH(3.141592653589793238463);",
                    0xEC => "FPUSH(0.301029995663981195214);",
                    0xED => "FPUSH(0.693147180559945309417);",
                    0xEE => "FPUSH(0.0);",
                    0xF0 => "ST(0)=exp2(ST(0))-1.0;",
                    0xF1 => "ST(1)=ST(1)*log2(ST(0)); FPOP();",
                    0xF2 => "ST(0)=tan(ST(0)); FPUSH(1.0); c->fsw_c&=~0x400;",
                    0xF3 => "ST(1)=atan2(ST(1),ST(0)); FPOP();",
                    0xF5 => "ST(0)=remainder(ST(0),ST(1)); c->fsw_c&=~0x400;",
                    0xF6 => "c->ftop=(c->ftop-1)&7;",
                    0xF7 => "c->ftop=(c->ftop+1)&7;",
                    0xF8 => "ST(0)=fmod(ST(0),ST(1)); c->fsw_c&=~0x400;",
                    0xF9 => "ST(1)=ST(1)*log2(ST(0)+1.0); FPOP();",
                    0xFA => "ST(0)=sqrt(ST(0));",
                    0xFB => "{ f64 v=ST(0); ST(0)=sin(v); FPUSH(cos(v)); c->fsw_c&=~0x400; }",
                    0xFC => "ST(0)=x2_frnd(c,ST(0));",
                    0xFD => "ST(0)=ldexp(ST(0),(int)trunc(ST(1)));",
                    0xFE => "ST(0)=sin(ST(0)); c->fsw_c&=~0x400;",
                    0xFF => "ST(0)=cos(ST(0)); c->fsw_c&=~0x400;",
                    _ => "",
                };
                if !s.is_empty() {
                    return lit(s);
                }
            }
            0xDA => {
                if modrm == 0xE9 {
                    return lit("FCOM(ST(0),ST(1)); FPOP(); FPOP();");
                }
                const CND: [&str; 4] = ["cf", "zf", "(cf|zf)", "PF()"];
                if reg < 4 {
                    return one(format!("if ({}) ST(0)={si};", CND[reg]));
                }
            }
            0xDB => {
                if modrm == 0xE2 {
                    return lit("c->fsw_c&=0x4700;");
                }
                if modrm == 0xE3 {
                    return lit("x2_fninit(c);");
                }
                if reg == 5 || reg == 6 {
                    return one(format!("FCOMI(ST(0),{si});"));
                }
                const CND: [&str; 4] = ["!cf", "!zf", "!(cf|zf)", "!PF()"];
                if reg < 4 {
                    return one(format!("if ({}) ST(0)={si};", CND[reg]));
                }
            }
            0xDD => match reg {
                0 => return Ok(vec![]), // ffree
                2 => return one(format!("{si}=ST(0);")),
                3 => return one(format!("{si}=ST(0); FPOP();")),
                4 => return one(format!("FCOM(ST(0),{si});")),
                5 => return one(format!("FCOM(ST(0),{si}); FPOP();")),
                _ => {}
            },
            0xDF => {
                if modrm == 0xE0 {
                    return lit("SET16(eax,FSW());");
                }
                if reg == 5 || reg == 6 {
                    return one(format!("FCOMI(ST(0),{si}); FPOP();"));
                }
            }
            _ => {}
        }
        unsup(format!("x87 {op:02x} {modrm:02x}"))
    }
}
