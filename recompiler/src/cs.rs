// Thin layer over Capstone's C API (capstone-sys): one handle and one instruction
// buffer per user, read through the raw detail structures.
use capstone_sys::*;
use std::ffi::CStr;

pub use capstone_sys::x86_insn as Ins;
pub use capstone_sys::x86_op_type as OpType;

// X86_EFLAGS_* from capstone/x86.h (macros: not in the generated bindings)
pub const EF_MODIFY_AF: u64 = 1 << 0;
pub const EF_MODIFY_CF: u64 = 1 << 1;
pub const EF_MODIFY_SF: u64 = 1 << 2;
pub const EF_MODIFY_ZF: u64 = 1 << 3;
pub const EF_MODIFY_PF: u64 = 1 << 4;
pub const EF_MODIFY_OF: u64 = 1 << 5;
pub const EF_RESET_OF: u64 = 1 << 21;
pub const EF_RESET_CF: u64 = 1 << 22;
pub const EF_RESET_SF: u64 = 1 << 25;
pub const EF_RESET_AF: u64 = 1 << 26;
pub const EF_RESET_PF: u64 = 1 << 29;
pub const EF_SET_CF: u64 = 1 << 30;
pub const EF_TEST_OF: u64 = 1 << 33;
pub const EF_TEST_SF: u64 = 1 << 34;
pub const EF_TEST_ZF: u64 = 1 << 35;
pub const EF_TEST_PF: u64 = 1 << 36;
pub const EF_TEST_CF: u64 = 1 << 37;
pub const EF_UNDEFINED_OF: u64 = 1 << 40;
pub const EF_UNDEFINED_SF: u64 = 1 << 41;
pub const EF_UNDEFINED_ZF: u64 = 1 << 42;
pub const EF_UNDEFINED_PF: u64 = 1 << 43;
pub const EF_UNDEFINED_AF: u64 = 1 << 44;
pub const EF_UNDEFINED_CF: u64 = 1 << 45;
pub const EF_TEST_AF: u64 = 1 << 50;
pub const EF_RESET_ZF: u64 = 1 << 51;
pub const EF_SET_OF: u64 = 1 << 52;
pub const EF_SET_SF: u64 = 1 << 53;
pub const EF_SET_ZF: u64 = 1 << 54;
pub const EF_SET_AF: u64 = 1 << 55;
pub const EF_SET_PF: u64 = 1 << 56;

pub const REG_FS: u32 = x86_reg::X86_REG_FS;
pub const REG_GS: u32 = x86_reg::X86_REG_GS;
pub const GRP_FPU: u8 = x86_insn_group::X86_GRP_FPU as u8;

pub struct Cs {
    h: csh,
    ci: *mut cs_insn,
}

impl Cs {
    pub fn new() -> Cs {
        let mut h: csh = 0;
        // SAFETY: plain Capstone set-up; the handle and buffer live as long as Cs
        unsafe {
            if cs_open(cs_arch::CS_ARCH_X86, cs_mode::CS_MODE_32, &mut h) != cs_err::CS_ERR_OK {
                panic!("cs_open failed");
            }
            cs_option(h, cs_opt_type::CS_OPT_DETAIL, cs_opt_value::CS_OPT_ON as usize);
            let ci = cs_malloc(h);
            Cs { h, ci }
        }
    }

    /// Decodes one instruction at `addr` from `code` into the buffer.
    pub fn disasm(&self, code: &[u8], addr: u32) -> Option<Insn<'_>> {
        let mut p = code.as_ptr();
        let mut n = code.len();
        let mut a = addr as u64;
        // SAFETY: p/n describe `code`; ci is this handle's buffer
        let ok = !code.is_empty() && unsafe { cs_disasm_iter(self.h, &mut p, &mut n, &mut a, self.ci) };
        if ok {
            Some(Insn { i: unsafe { &*self.ci } })
        } else {
            None
        }
    }

    pub fn reg_name(&self, reg: u32) -> String {
        // SAFETY: Capstone returns a static string, or null for an invalid id
        unsafe {
            let p = cs_reg_name(self.h, reg);
            if p.is_null() {
                String::new()
            } else {
                CStr::from_ptr(p).to_string_lossy().into_owned()
            }
        }
    }
}

impl Drop for Cs {
    fn drop(&mut self) {
        unsafe {
            cs_free(self.ci, 1);
            cs_close(&mut self.h);
        }
    }
}

/// The last decoded instruction (valid until the next disasm on the same Cs).
#[derive(Clone, Copy)]
pub struct Insn<'a> {
    i: &'a cs_insn,
}

impl<'a> Insn<'a> {
    pub fn id(&self) -> u32 {
        self.i.id
    }
    pub fn address(&self) -> u64 {
        self.i.address
    }
    pub fn size(&self) -> u16 {
        self.i.size
    }
    pub fn mnemonic(&self) -> String {
        unsafe { CStr::from_ptr(self.i.mnemonic.as_ptr()) }.to_string_lossy().into_owned()
    }
    pub fn op_str(&self) -> String {
        unsafe { CStr::from_ptr(self.i.op_str.as_ptr()) }.to_string_lossy().into_owned()
    }
    fn detail(&self) -> &'a cs_detail {
        unsafe { &*self.i.detail }
    }
    fn x86(&self) -> &'a cs_x86 {
        unsafe { &self.detail().__bindgen_anon_1.x86 }
    }
    pub fn groups(&self) -> &'a [u8] {
        let d = self.detail();
        &d.groups[..d.groups_count as usize]
    }
    pub fn eflags(&self) -> u64 {
        unsafe { self.x86().__bindgen_anon_1.eflags }
    }
    pub fn op_count(&self) -> usize {
        self.x86().op_count as usize
    }
    /// All eight operand slots, as the C API exposes them (unused ones are zeroed).
    pub fn ops(&self) -> [Op<'a>; 8] {
        let x = self.x86();
        std::array::from_fn(|k| Op { o: &x.operands[k] })
    }
}

#[derive(Clone, Copy)]
pub struct Op<'a> {
    o: &'a cs_x86_op,
}

impl Op<'_> {
    pub fn is_reg(&self) -> bool {
        self.o.type_ == OpType::X86_OP_REG
    }
    pub fn is_imm(&self) -> bool {
        self.o.type_ == OpType::X86_OP_IMM
    }
    pub fn is_mem(&self) -> bool {
        self.o.type_ == OpType::X86_OP_MEM
    }
    pub fn size(&self) -> i32 {
        self.o.size as i32
    }
    pub fn reg(&self) -> u32 {
        unsafe { self.o.__bindgen_anon_1.reg }
    }
    pub fn imm(&self) -> i64 {
        unsafe { self.o.__bindgen_anon_1.imm }
    }
    pub fn mem(&self) -> Mem {
        let m = unsafe { &self.o.__bindgen_anon_1.mem };
        Mem { segment: m.segment, base: m.base, index: m.index, scale: m.scale, disp: m.disp }
    }
}

#[derive(Clone, Copy, Default)]
pub struct Mem {
    pub segment: u32,
    pub base: u32,
    pub index: u32,
    pub scale: i32,
    pub disp: i64,
}
