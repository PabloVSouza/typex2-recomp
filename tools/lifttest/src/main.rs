// lifttest: differential test of x2recomp's instruction lifting against Unicorn.
//
//   x2recomp <game.exe> build/lifttest/tests.c    (emits single-instruction tests)
//   cargo build --release -p lifttest             (compiles them in; X2_LIFTTEST_C for another path)
//   lifttest <game.exe> [trials] [filter]
//
// Each test runs one real instruction from the game twice - in Unicorn and as
// lifted C - from identical random register/flag/memory state, and compares
// GPRs, EFLAGS (minus architecturally undefined bits), XMM registers and a
// scratch memory window. Memory operands are steered into the scratch window by
// pointing every register at it on half of the trials.
use std::ffi::{c_char, c_void, CStr};
use std::process::ExitCode;

use unicorn_engine::unicorn_const::{Arch, Mode, Prot};
use unicorn_engine::{RegisterX86 as X, Unicorn};

#[repr(C)]
#[derive(Clone, Copy, Default)]
struct LtState {
    regs: [u32; 8],
    eflags: u32,
    xmm: [[u8; 16]; 8],
    st: [f64; 8],
    mm: [[u8; 8]; 8],
    ftop: u32,
    fsw_c: u32,
}

extern "C" {
    fn lt_init() -> *mut u8;
    fn lt_count() -> u32;
    fn lt_addr(i: u32) -> u32;
    fn lt_len(i: u32) -> u32;
    fn lt_text(i: u32) -> *const c_char;
    fn lt_st80(v: f64, out: *mut u8);
    fn lt_ld80(b: *const u8) -> f64;
    fn lt_run(i: u32, s: *mut LtState);
    // the crate reads x87 registers only by stack position; these are physical (FP0..7)
    fn uc_reg_read(uc: *mut c_void, regid: i32, value: *mut c_void) -> i32;
    fn uc_reg_write(uc: *mut c_void, regid: i32, value: *const c_void) -> i32;
}

const SCRATCH: u32 = 0x20000000;
const SCRATCH_SIZE: u32 = 0x40000; // 256 KiB window

/// std::mt19937, so trials stay the same as they always were for a given seed
struct Mt19937 {
    mt: [u32; 624],
    i: usize,
}

impl Mt19937 {
    fn new(seed: u32) -> Self {
        let mut mt = [0u32; 624];
        mt[0] = seed;
        for i in 1..624 {
            mt[i] = 1812433253u32.wrapping_mul(mt[i - 1] ^ (mt[i - 1] >> 30)).wrapping_add(i as u32);
        }
        Mt19937 { mt, i: 624 }
    }
    fn next(&mut self) -> u32 {
        if self.i >= 624 {
            for k in 0..624 {
                let y = (self.mt[k] & 0x80000000) | (self.mt[(k + 1) % 624] & 0x7fffffff);
                let mut v = self.mt[(k + 397) % 624] ^ (y >> 1);
                if y & 1 != 0 {
                    v ^= 0x9908b0df;
                }
                self.mt[k] = v;
            }
            self.i = 0;
        }
        let mut y = self.mt[self.i];
        self.i += 1;
        y ^= y >> 11;
        y ^= (y << 7) & 0x9d2c5680;
        y ^= (y << 15) & 0xefc60000;
        y ^ (y >> 18)
    }
}

/// the image as the loader maps it (sections at their RVAs)
fn load_image(path: &str) -> Option<(u32, u32, Vec<u8>)> {
    let f = std::fs::read(path).ok()?;
    if f.len() < 0x400 {
        return None;
    }
    let u16at = |o: usize| f[o] as u32 | (f[o + 1] as u32) << 8;
    let u32at = |o: usize| u16at(o) | u16at(o + 2) << 16;
    let nt = u32at(0x3C) as usize;
    let (fh, oh) = (nt + 4, nt + 24);
    let (nsec, opt) = (u16at(fh + 2), u16at(fh + 16) as usize);
    let (base, size) = (u32at(oh + 28), u32at(oh + 56));
    let mut image = vec![0u8; size as usize];
    let n = (u32at(oh + 60) as usize).min(f.len());
    image[..n].copy_from_slice(&f[..n]);
    let mut sh = oh + opt;
    for _ in 0..nsec {
        let (vs, rva, rs, ro) = (u32at(sh + 8), u32at(sh + 12), u32at(sh + 16), u32at(sh + 20));
        let n = if vs != 0 { vs } else { rs }.min(rs);
        if rva + n <= size && (ro + n) as usize <= f.len() {
            image[rva as usize..(rva + n) as usize].copy_from_slice(&f[ro as usize..(ro + n) as usize]);
        }
        sh += 40;
    }
    Some((base, size, image))
}

/// flags each mnemonic leaves undefined (bits to ignore when comparing)
fn undefined_flags(m: &str) -> u32 {
    const CF: u32 = 1;
    const PF: u32 = 4;
    const AF: u32 = 0x10;
    const ZF: u32 = 0x40;
    const SF: u32 = 0x80;
    const OF: u32 = 0x800;
    match m {
        "and" | "or" | "xor" | "test" => AF,
        "shl" | "sal" | "shr" | "sar" | "shld" | "shrd" => AF | OF,
        "rol" | "ror" | "rcl" | "rcr" => OF,
        "mul" | "imul" => PF | AF | ZF | SF,
        "div" | "idiv" => CF | PF | AF | ZF | SF | OF,
        "bsf" | "bsr" => CF | PF | AF | SF | OF,
        "bt" | "bts" | "btr" | "btc" => PF | AF | ZF | SF | OF,
        _ => 0,
    }
}

/// printf's %g
fn fmt_g(v: f64) -> String {
    if v.is_nan() {
        return if v.is_sign_negative() { "-nan" } else { "nan" }.into();
    }
    if v.is_infinite() {
        return if v < 0.0 { "-inf" } else { "inf" }.into();
    }
    if v == 0.0 {
        return if v.is_sign_negative() { "-0" } else { "0" }.into();
    }
    let e = format!("{v:.5e}");
    let (mant, exp) = e.split_once('e').unwrap();
    let exp: i32 = exp.parse().unwrap();
    let trim = |s: String| if s.contains('.') { s.trim_end_matches('0').trim_end_matches('.').to_string() } else { s };
    if !(-4..6).contains(&exp) {
        format!("{}e{}{:02}", trim(mant.to_string()), if exp < 0 { '-' } else { '+' }, exp.abs())
    } else {
        trim(format!("{:.*}", (5 - exp) as usize, v))
    }
}

const UC_GPR: [X; 8] = [X::EAX, X::ECX, X::EDX, X::EBX, X::ESP, X::EBP, X::ESI, X::EDI];
const GPR_NAME: [&str; 8] = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"];

fn main() -> ExitCode {
    let argv: Vec<String> = std::env::args().collect();
    if argv.len() < 2 {
        eprintln!("usage: lifttest <game.exe> [trials] [mnemonic-filter]");
        return ExitCode::from(2);
    }
    let Some((img_base, img_size, image)) = load_image(&argv[1]) else { return ExitCode::from(1) };
    let trials: i32 = argv.get(2).map(|s| s.parse().unwrap_or(0)).unwrap_or(16);
    let filter = argv.get(3);

    // SAFETY: the shim's guest memory: 4 GiB reserved, indexed by guest address
    let mem = unsafe { lt_init() };
    if mem.is_null() {
        eprintln!("lifttest: cannot reserve guest memory");
        return ExitCode::from(1);
    }
    let guest = |a: u32, n: usize| unsafe { std::slice::from_raw_parts_mut(mem.add(a as usize), n) };

    let Ok(mut uc) = Unicorn::new(Arch::X86, Mode::MODE_32) else { return ExitCode::from(1) };
    let h = uc.get_handle() as *mut c_void;
    let _ = uc.mem_map(img_base as u64, ((img_size + 0xFFF) & !0xFFF) as u64, Prot::ALL);
    let _ = uc.mem_map(SCRATCH as u64, SCRATCH_SIZE as u64, Prot::ALL);

    let mut rng = Mt19937::new(12345);
    let mut scratch = vec![0u8; SCRATCH_SIZE as usize];
    let (mut failed_tests, mut run) = (0, 0);
    let count = unsafe { lt_count() };
    for t in 0..count {
        let (addr, len) = unsafe { (lt_addr(t), lt_len(t)) };
        let text = unsafe { CStr::from_ptr(lt_text(t)) }.to_string_lossy().into_owned();
        let mn = text.split(' ').next().unwrap();
        if filter.is_some_and(|f| !text.contains(f.as_str())) {
            continue;
        }
        let undef = undefined_flags(mn);
        let x87 = text.starts_with('f');
        let mut fails = 0;
        let mut k = 0;
        while k < trials && fails == 0 {
            // random state; on even trials every register points into scratch
            let mut regs = [0u32; 8];
            for r in &mut regs {
                *r = if k & 1 != 0 { rng.next() } else { SCRATCH + 0x10000 + ((rng.next() % 0x20000) & !3) };
                if k & 2 != 0 {
                    *r &= 0xFF; // small values exercise shifts/counts
                }
            }
            regs[4] = SCRATCH + 0x30000 + ((rng.next() % 0x1000) & !3); // esp always valid
            if k & 1 == 0 {
                regs[1] &= 0x3F; // keep rep counts sane
            }
            let flags = (rng.next() & 0x8D5) | 2; // CF PF AF ZF SF OF, DF clear
            for b in scratch.iter_mut() {
                *b = rng.next() as u8;
            }
            let mut xmm = [[0u8; 16]; 8];
            for x in xmm.iter_mut() {
                for b in x.iter_mut() {
                    *b = rng.next() as u8;
                }
            }
            // floats with sane exponents for SSE arithmetic
            for x in xmm.iter_mut() {
                for l in 0..4 {
                    let f = ((rng.next() % 20001) as i32 - 10000) as f32 / 64.0;
                    x[4 * l..4 * l + 4].copy_from_slice(&f.to_le_bytes());
                }
            }
            // x87 stack: 8 valid registers holding modest doubles, TOP = 0
            let mut st = [0f64; 8];
            for s in st.iter_mut() {
                *s = ((rng.next() % 200001) as i32 - 100000) as f64 / 128.0;
            }

            // --- reference: unicorn
            let _ = uc.mem_write(img_base as u64, &image);
            let _ = uc.mem_write(SCRATCH as u64, &scratch);
            for r in 0..8 {
                let _ = uc.reg_write(UC_GPR[r], regs[r] as u64);
            }
            let _ = uc.reg_write(X::EFLAGS, (flags | 0x200) as u64); // IF set, as in user mode on Windows
            for (i, x) in xmm.iter().enumerate() {
                let _ = uc.reg_write_long(X::XMM0 as i32 + i as i32, x);
            }
            let _ = uc.reg_write(X::MXCSR, 0x1F80);
            let _ = uc.reg_write(X::FPCW, 0x27F);
            let _ = uc.reg_write(X::FPSW, 0);
            let _ = uc.reg_write(X::FPTAG, 0);
            for (i, &v) in st.iter().enumerate() {
                let mut f80 = [0u8; 16]; // uc_x86_float80: 64-bit mantissa, 16-bit sign/exponent
                unsafe {
                    lt_st80(v, f80.as_mut_ptr());
                    uc_reg_write(h, X::FP0 as i32 + i as i32, f80.as_ptr().cast());
                }
            }
            let err = uc.emu_start(addr as u64, (addr + len) as u64, 0, 0);

            // --- lifted
            guest(img_base, image.len()).copy_from_slice(&image);
            guest(SCRATCH, scratch.len()).copy_from_slice(&scratch);
            let mut s = LtState { regs, eflags: flags, xmm, st, ..Default::default() };
            for i in 0..8 {
                // MMX registers alias the x87 mantissas
                let mut f80 = [0u8; 16];
                unsafe { uc_reg_read(h, X::FP0 as i32 + i as i32, f80.as_mut_ptr().cast()) };
                s.mm[i].copy_from_slice(&f80[..8]);
            }

            if err.is_err() {
                k += 1;
                continue; // faulting inputs (e.g. bad address, #DE): skip
            }
            unsafe { lt_run(t, &mut s) };
            run += 1;

            let mut why = String::new();
            for r in 0..8 {
                let v = uc.reg_read(UC_GPR[r]).unwrap_or(0) as u32;
                if v != s.regs[r] {
                    why += &format!(" {}={:08x} want {:08x}", GPR_NAME[r], s.regs[r], v);
                }
            }
            let uf = uc.reg_read(X::EFLAGS).unwrap_or(0) as u32;
            let mask = 0x8D5 & !undef;
            if (uf & mask) != (s.eflags & mask) {
                why += &format!(" eflags={:03x} want {:03x} (in {:03x})", s.eflags & mask, uf & mask, flags & 0x8D5);
            }
            if x87 {
                let sw = uc.reg_read(X::FPSW).unwrap_or(0) as u32;
                let top = (sw >> 11) & 7;
                if top != (s.ftop & 7) || (sw & 0x4500) != (s.fsw_c & 0x4500) {
                    why += &format!(" top/cc={}/{:04x} want {}/{:04x}", s.ftop & 7, s.fsw_c & 0x4500, top, sw & 0x4500);
                }
                for i in 0..8 {
                    let mut f80 = [0u8; 16];
                    let want = unsafe {
                        uc_reg_read(h, X::FP0 as i32 + i as i32, f80.as_mut_ptr().cast()); // physical register i
                        lt_ld80(f80.as_ptr())
                    };
                    let got = s.st[i];
                    let tol = 1e-9 * (want.abs() + 1.0);
                    let close = (want - got).abs() <= tol; // false for NaN
                    if !close && !(want.is_nan() && got.is_nan()) {
                        why += &format!(" st[{i}]={} want {}", fmt_g(got), fmt_g(want));
                    }
                }
            } else {
                for i in 0..8 {
                    let v = uc.reg_read_long(X::XMM0 as i32 + i as i32).unwrap_or_default();
                    if v[..] != s.xmm[i][..] {
                        let u = |b: &[u8], j: usize| u32::from_le_bytes(b[4 * j..4 * j + 4].try_into().unwrap());
                        let c = &s.xmm[i];
                        why += &format!(
                            " xmm{i}={:08x}:{:08x}:{:08x}:{:08x} want {:08x}:{:08x}:{:08x}:{:08x}",
                            u(c, 3),
                            u(c, 2),
                            u(c, 1),
                            u(c, 0),
                            u(&v, 3),
                            u(&v, 2),
                            u(&v, 1),
                            u(&v, 0)
                        );
                    }
                }
            }
            let mut refm = vec![0u8; SCRATCH_SIZE as usize];
            let _ = uc.mem_read(SCRATCH as u64, &mut refm);
            let got = guest(SCRATCH, SCRATCH_SIZE as usize);
            if let Some(o) = (0..refm.len()).find(|&o| refm[o] != got[o]) {
                why += &format!(" mem[{:08x}]={:02x} want {:02x}", SCRATCH + o as u32, got[o], refm[o]);
            }
            if !why.is_empty() {
                fails += 1;
                println!("FAIL {addr:08x} {text:<40}{why}");
                println!(
                    "     in: eax={:08x} ecx={:08x} edx={:08x} ebx={:08x} esp={:08x} ebp={:08x} esi={:08x} edi={:08x} fl={flags:03x}",
                    regs[0], regs[1], regs[2], regs[3], regs[4], regs[5], regs[6], regs[7]
                );
            }
            k += 1;
        }
        if fails != 0 {
            failed_tests += 1;
        }
    }
    println!("{count} tests, {run} executions, {failed_tests} failing tests");
    if failed_tests != 0 {
        ExitCode::from(1)
    } else {
        ExitCode::SUCCESS
    }
}
