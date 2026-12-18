// Recursive-descent code discovery for x86-32.
//
// Policy, chosen for robustness over minimality:
//  * Functions may overlap / share code. A branch to a known function entry is
//    a tail call; any other branch target is pulled into the current function.
//  * Entries: PE entry, TLS callbacks, direct call targets, code addresses used
//    as immediates in code (push offset fn), dword-aligned pointers in data
//    sections (vtables, callback/SEH tables, thread procs), and 16-aligned
//    starts after int3/nop padding in otherwise-unreached .text.
//  * Undecodable bytes become a trap terminator, so a wrong noreturn guess
//    degrades to a runtime abort instead of a broken build.
use std::cell::RefCell;
use std::collections::{BTreeMap, BTreeSet, HashMap};
use std::rc::Rc;

use crate::cs::{Cs, Ins};
use crate::pe::{Image, Import};

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Kind {
    Seq,
    Jcc,
    Jmp,
    Call,
    Ret,
    IJmp,
    ICall,
    Trap,
}

#[derive(Clone, Copy, Default)]
pub struct MemRef {
    pub base: u32,
    pub index: u32,
    pub scale: i32,
    pub disp: u32,
    pub valid: bool,
}

pub struct Insn {
    pub addr: u32,
    pub size: u8,
    pub kind: Kind,
    pub target: u32,    // direct branch/call target
    pub mem: MemRef,    // for indirect jmp/call through memory
    pub imms: Vec<u32>, // immediates / lea disps that may be code ptrs
    // jump-table bound recovery
    pub is_cmp_imm: bool,
    pub cmp_imm: i64,
    pub is_and_imm: bool,
    pub and_imm: i64,
    pub is_movzx_byte_mem: bool,
    pub movzx_disp: u32,
}

#[derive(Default)]
pub struct Block {
    #[allow(dead_code)]
    pub start: u32,
    pub insns: Vec<Rc<Insn>>,
    pub succs: Vec<u32>,
    pub table: Vec<u32>, // jump table targets if terminator is indexed ijmp
}

#[derive(Default)]
pub struct Function {
    pub entry: u32,
    pub blocks: BTreeMap<u32, Block>,
}

// RaiseException is not here: it returns when a handler or debugger continues
// (MSVC's SetThreadName raises 0x406D1388 and carries on, which we emulate)
const NORETURN_IMPORTS: &[&str] =
    &["ExitProcess", "ExitThread", "TerminateProcess", "FatalAppExitA", "FreeLibraryAndExitThread"];

fn is_jcc(id: u32) -> bool {
    use Ins::*;
    [
        X86_INS_JO,
        X86_INS_JNO,
        X86_INS_JB,
        X86_INS_JAE,
        X86_INS_JE,
        X86_INS_JNE,
        X86_INS_JBE,
        X86_INS_JA,
        X86_INS_JS,
        X86_INS_JNS,
        X86_INS_JP,
        X86_INS_JNP,
        X86_INS_JL,
        X86_INS_JGE,
        X86_INS_JLE,
        X86_INS_JG,
        X86_INS_JCXZ,
        X86_INS_JECXZ,
        X86_INS_LOOP,
        X86_INS_LOOPE,
        X86_INS_LOOPNE,
    ]
    .iter()
    .any(|&i| i as u32 == id)
}

pub struct Discovery<'a> {
    pub img: &'a Image,
    pub funcs: BTreeMap<u32, Function>,
    pub entries: BTreeSet<u32>,
    pub data_in_code: Vec<(u32, u32)>, // jump/index tables in .text
    cs: Cs,
    cache: RefCell<HashMap<u32, Rc<Insn>>>,
}

impl<'a> Discovery<'a> {
    pub fn new(img: &'a Image) -> Self {
        Discovery {
            img,
            funcs: BTreeMap::new(),
            entries: BTreeSet::new(),
            data_in_code: Vec::new(),
            cs: Cs::new(),
            cache: RefCell::new(HashMap::new()),
        }
    }

    pub fn decode(&self, va: u32) -> Rc<Insn> {
        if let Some(i) = self.cache.borrow().get(&va) {
            return i.clone();
        }
        let mut ins = Insn {
            addr: va,
            size: 1,
            kind: Kind::Trap,
            target: 0,
            mem: MemRef::default(),
            imms: Vec::new(),
            is_cmp_imm: false,
            cmp_imm: 0,
            is_and_imm: false,
            and_imm: 0,
            is_movzx_byte_mem: false,
            movzx_disp: 0,
        };
        let img = self.img;
        if let Some(c) = if img.is_code(va) { self.cs.disasm(img.code(va), va) } else { None } {
            ins.size = c.size() as u8;
            let id = c.id();
            let o = c.ops();
            let nops = c.op_count();
            ins.kind = Kind::Seq;
            for op in &o[..nops] {
                if op.is_imm() {
                    ins.imms.push(op.imm() as u32);
                } else if op.is_mem() && id == Ins::X86_INS_LEA as u32 && op.mem().base == 0 && op.mem().index == 0 {
                    ins.imms.push(op.mem().disp as u32);
                }
            }
            if id == Ins::X86_INS_CMP as u32 && nops == 2 && o[1].is_imm() {
                ins.is_cmp_imm = true;
                ins.cmp_imm = o[1].imm();
            }
            if id == Ins::X86_INS_AND as u32 && nops == 2 && o[1].is_imm() && o[0].is_reg() {
                ins.is_and_imm = true;
                ins.and_imm = o[1].imm();
            }
            if id == Ins::X86_INS_MOVZX as u32 && nops == 2 && o[1].is_mem() && o[1].size() == 1 && o[1].mem().disp != 0
            {
                ins.is_movzx_byte_mem = true;
                ins.movzx_disp = o[1].mem().disp as u32;
            }
            let is = |i: Ins| id == i as u32;
            let branch = is(Ins::X86_INS_CALL) || is(Ins::X86_INS_JMP) || is_jcc(id);
            if is(Ins::X86_INS_RET) || is(Ins::X86_INS_RETF) || is(Ins::X86_INS_IRET) || is(Ins::X86_INS_IRETD) {
                ins.kind = Kind::Ret;
            } else if is(Ins::X86_INS_INT3)
                || is(Ins::X86_INS_HLT)
                || is(Ins::X86_INS_UD2)
                || is(Ins::X86_INS_LJMP)
                || is(Ins::X86_INS_LCALL)
                || is(Ins::X86_INS_INTO)
            {
                ins.kind = Kind::Trap;
            } else if branch {
                let op = o[0];
                let direct = op.is_imm();
                if direct {
                    ins.target = op.imm() as u32;
                    ins.imms.clear();
                } else if op.is_mem() {
                    let m = op.mem();
                    ins.mem = MemRef { base: m.base, index: m.index, scale: m.scale, disp: m.disp as u32, valid: true };
                }
                ins.kind = if is(Ins::X86_INS_CALL) {
                    if direct {
                        Kind::Call
                    } else {
                        Kind::ICall
                    }
                } else if is(Ins::X86_INS_JMP) {
                    if direct {
                        Kind::Jmp
                    } else {
                        Kind::IJmp
                    }
                } else {
                    Kind::Jcc
                };
            }
        }
        let ins = Rc::new(ins);
        self.cache.borrow_mut().insert(va, ins.clone());
        ins
    }

    pub fn import_of(&self, ins: &Insn) -> Option<&'a Import> {
        if !ins.mem.valid || ins.mem.base != 0 || ins.mem.index != 0 {
            return None;
        }
        self.img.imports.get(&ins.mem.disp)
    }

    pub fn is_noreturn_call(&self, ins: &Insn) -> bool {
        if ins.kind != Kind::ICall {
            return false;
        }
        self.import_of(ins).is_some_and(|imp| NORETURN_IMPORTS.contains(&imp.name.as_str()))
    }

    fn jump_table(&mut self, blk: &[Rc<Insn>], ij: &Insn, out: &mut Vec<u32>) -> bool {
        let img = self.img;
        let m = ij.mem;
        if m.base != 0 || m.index == 0 || m.scale != 4 {
            return false;
        }
        let mut bound: i64 = -1;
        let mut byte_table: i64 = -1;
        for p in blk[..blk.len() - 1].iter().rev() {
            if p.is_movzx_byte_mem && byte_table < 0 {
                byte_table = p.movzx_disp as i64;
            }
            if p.is_cmp_imm {
                bound = p.cmp_imm + 1;
                break;
            }
            if p.is_and_imm && p.and_imm >= 0 && p.and_imm < 256 {
                bound = p.and_imm + 1;
                break;
            }
        }
        let mut n: i64 = -1;
        if byte_table >= 0 && bound > 0 && bound < 65536 && img.in_image(byte_table as u32) {
            let mut mx = 0i32;
            for k in 0..bound {
                mx = mx.max(img.u8((byte_table + k) as u32) as i32);
            }
            n = mx as i64 + 1;
            self.data_in_code.push((byte_table as u32, (byte_table + bound) as u32));
        } else if bound > 0 && bound < 65536 {
            n = bound;
        }
        let mut k: i64 = 0;
        while n < 0 || k < n {
            let slot = m.disp.wrapping_add(4u32.wrapping_mul(k as u32));
            if !img.in_image(slot) {
                break;
            }
            let t = img.u32(slot);
            if k > 4096 {
                break;
            }
            if !img.is_code(t) {
                if n < 0 {
                    break; // unbounded: the first non-code entry ends the table
                }
                k += 1;
                continue; // bounded: unused slots (e.g. index 0 of `and eax,3`) may hold anything
            }
            out.push(t);
            k += 1;
        }
        // Negative indices (e.g. MSVC memmove's `jmp [ecx*4+TrailDownVec]` with
        // ecx in -7..0): code pointers directly below the base belong to the table.
        let mut lo = m.disp;
        for k in 1..=16u32 {
            let slot = m.disp.wrapping_sub(4 * k);
            if !img.in_image(slot) {
                break;
            }
            let t = img.u32(slot);
            if !img.is_code(t) || t == slot {
                break;
            }
            out.push(t);
            lo = slot;
        }
        if out.is_empty() {
            return false;
        }
        if lo < m.disp {
            self.data_in_code.push((lo, m.disp));
        }
        let cnt = if n > 0 { n } else { out.len() as i64 };
        self.data_in_code.push((m.disp, m.disp.wrapping_add(4u32.wrapping_mul(cnt as u32))));
        true
    }

    fn explore(&mut self, entry: u32, calls: &mut BTreeSet<u32>) -> Function {
        let img = self.img;
        let mut fun = Function { entry, blocks: BTreeMap::new() };
        let mut work = vec![entry];
        while let Some(start) = work.pop() {
            if fun.blocks.contains_key(&start) {
                continue;
            }
            let mut blk = Block { start, ..Default::default() };
            let mut va = start;
            loop {
                let ins = self.decode(va);
                blk.insns.push(ins.clone());
                let nxt = va.wrapping_add(ins.size as u32);
                let mut stop = true;
                match ins.kind {
                    Kind::Seq => stop = false,
                    Kind::Call => {
                        if img.is_code(ins.target) {
                            calls.insert(ins.target);
                        }
                        stop = false;
                    }
                    Kind::ICall => stop = self.is_noreturn_call(&ins),
                    Kind::Jcc => {
                        blk.succs.push(ins.target);
                        blk.succs.push(nxt);
                    }
                    Kind::Jmp => {
                        if !(self.entries.contains(&ins.target) && ins.target != entry) {
                            blk.succs.push(ins.target);
                        }
                    }
                    Kind::IJmp => {
                        let mut table = Vec::new();
                        if ins.mem.valid && self.jump_table(&blk.insns, &ins, &mut table) {
                            let uniq: BTreeSet<u32> = table.iter().copied().collect();
                            blk.succs.extend(uniq);
                        }
                        blk.table = table;
                    }
                    _ => {}
                }
                if stop {
                    break;
                }
                va = nxt;
                if fun.blocks.contains_key(&nxt) {
                    // ran into a known block: split here
                    blk.succs.push(nxt);
                    break;
                }
            }
            for &s in &blk.succs {
                if !fun.blocks.contains_key(&s) && s != start {
                    work.push(s);
                }
            }
            fun.blocks.insert(start, blk);
        }
        fun
    }

    fn data_code_pointers(&self) -> BTreeSet<u32> {
        let img = self.img;
        let mut out = BTreeSet::new();
        for s in img.sections.iter().filter(|s| !s.exec) {
            let mut va = s.start;
            while va.wrapping_add(4) <= s.end {
                let v = img.u32(va);
                if img.is_code(v) {
                    out.insert(v);
                }
                va = va.wrapping_add(4);
            }
        }
        out
    }

    /// how many distinct bytes discovered instructions and tables in code cover
    pub fn covered(&self) -> usize {
        let mut cov: Vec<u32> = Vec::new();
        for f in self.funcs.values() {
            for b in f.blocks.values() {
                for i in &b.insns {
                    let mut a = i.addr;
                    while a < i.addr.wrapping_add(i.size as u32) {
                        cov.push(a);
                        a = a.wrapping_add(1);
                    }
                }
            }
        }
        for &(a, b) in &self.data_in_code {
            let mut x = a;
            while x < b {
                cov.push(x);
                x += 1;
            }
        }
        cov.sort_unstable();
        cov.dedup();
        cov.len()
    }

    fn gap_candidates(&self) -> Vec<u32> {
        // byte-granular coverage bitmap over executable sections
        let img = self.img;
        let mut out = Vec::new();
        let mut cov = vec![false; img.size as usize];
        for f in self.funcs.values() {
            for b in f.blocks.values() {
                for i in &b.insns {
                    let mut a = i.addr;
                    while a < i.addr.wrapping_add(i.size as u32) && img.in_image(a) {
                        cov[(a - img.base) as usize] = true;
                        a += 1;
                    }
                }
            }
        }
        for &(a, b) in &self.data_in_code {
            let mut x = a;
            while x < b && img.in_image(x) {
                cov[(x - img.base) as usize] = true;
                x += 1;
            }
        }
        let c = |va: u32| cov[(va.wrapping_sub(img.base)) as usize];
        for s in img.sections.iter().filter(|s| s.exec) {
            let mut va = s.start;
            while va < s.end {
                if c(va) {
                    va += 1;
                    continue;
                }
                let mut end = va;
                while end < s.end && !c(end) {
                    end += 1;
                }
                for a in va..end {
                    let b = img.u8(a);
                    if b == 0xCC || b == 0x90 || b == 0x00 || (a & 15) != 0 {
                        continue;
                    }
                    let prev = img.u8(a.wrapping_sub(1));
                    if (prev == 0xCC || prev == 0x90 || c(a.wrapping_sub(1))) && !self.entries.contains(&a) {
                        out.push(a);
                    }
                    break;
                }
                va = end;
            }
        }
        out
    }

    pub fn run(&mut self, extra: &[u32]) {
        let img = self.img;
        let mut work = vec![img.entry];
        work.extend(&img.tls_callbacks);
        work.extend(extra);
        // every other executable section starts with code: middleware linked as its
        // own section (KOF MI Regulation A's PSFD00) may be reached only through pointers
        for s in &img.sections {
            if s.exec && !(img.entry >= s.start && img.entry < s.end) {
                work.push(s.start);
            }
        }
        work.extend(self.data_code_pointers());
        self.entries.clear();
        let mut gap_tried = BTreeSet::new();
        self.funcs.clear();
        loop {
            while let Some(e) = work.pop() {
                if self.entries.contains(&e) || !img.is_code(e) || self.decode(e).kind == Kind::Trap {
                    continue;
                }
                self.entries.insert(e);
                let mut calls = BTreeSet::new();
                let fun = self.explore(e, &mut calls);
                for b in fun.blocks.values() {
                    for ins in b.insns.iter().filter(|i| i.kind == Kind::Seq) {
                        for &v in &ins.imms {
                            if img.is_code(v) && !self.entries.contains(&v) {
                                work.push(v);
                            }
                            // MSVC CRT x87 helpers (_CIsin, pow, ...): `mov edx, desc` and
                            // _trandisp jumps through four handlers at desc+0x10, which
                            // are unaligned (the aligned data scan misses them)
                            if !img.is_code(v) && img.in_image(v) && img.in_image(v.wrapping_add(0x1F)) {
                                let h = |k: u32| img.u32(v.wrapping_add(0x10 + 4 * k));
                                if (0..4).all(|k| img.is_code(h(k))) {
                                    for k in 0..4 {
                                        if !self.entries.contains(&h(k)) {
                                            work.push(h(k));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                for &c in &calls {
                    if !self.entries.contains(&c) {
                        work.push(c);
                    }
                }
                self.funcs.insert(e, fun);
            }
            // gap candidates that were rejected (traps, not code) must not come back
            work.clear();
            for g in self.gap_candidates() {
                if gap_tried.insert(g) {
                    work.push(g);
                }
            }
            if work.is_empty() {
                break;
            }
        }
        // Re-explore with the final entry set so jumps into other functions become
        // tail calls rather than inlined copies.
        let keys: Vec<u32> = self.funcs.keys().copied().collect();
        for e in keys {
            let mut calls = BTreeSet::new();
            let fun = self.explore(e, &mut calls);
            self.funcs.insert(e, fun);
        }
    }
}
