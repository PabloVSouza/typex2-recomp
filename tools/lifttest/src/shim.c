/* The C side of lifttest: guest memory, the runtime services generated code may
 * reference, and running one generated test on an X2Cpu built from LtState. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#include "x2/recomp.h"

typedef struct {
    u32 addr;
    u32 len;
    const char *text;
    void (*fn)(X2Cpu *);
} X2Test;
extern const X2Test x2_tests[];
extern const unsigned x2_test_count;

/* the state a test starts from and ends in (tools/lifttest/src/main.rs) */
typedef struct {
    u32 regs[8]; /* eax ecx edx ebx esp ebp esi edi */
    u32 eflags;
    u8 xmm[8][16];
    double st[8];
    u8 mm[8][8];
    u32 ftop, fsw_c;
} LtState;

u8 *x2_mem;
void x2_dispatch_call(X2Cpu *c, u32 a) { (void)c, (void)a; }
void x2_dispatch_jmp(X2Cpu *c, u32 a) { (void)c, (void)a; }
void x2_unimpl(X2Cpu *c, u32 va, const char *t) {
    (void)c;
    fprintf(stderr, "unimpl %08x %s\n", va, t);
    abort();
}
void x2_trap(X2Cpu *c, u32 a, const char *w) { (void)c, (void)a, (void)w; }
void x2_cpuid(X2Cpu *c) { (void)c; }
void x2_rdtsc(X2Cpu *c) { (void)c; }
void x2_mxcsr_changed(X2Cpu *c) { (void)c; }
void x2_fldenv(X2Cpu *c, u32 a) { (void)c, (void)a; }
void x2_fnstenv(X2Cpu *c, u32 a) { (void)c, (void)a; }
void x2_frstor(X2Cpu *c, u32 a) { (void)c, (void)a; }
void x2_fnsave(X2Cpu *c, u32 a) { (void)c, (void)a; }
void x2_fninit(X2Cpu *c) { (void)c; }

/* reserves the 4 GiB guest address space */
u8 *lt_init(void) {
    void *p = mmap(NULL, 0x100000000ull + 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_NORESERVE, -1, 0);
    x2_mem = p == MAP_FAILED ? NULL : (u8 *)p;
    return x2_mem;
}

unsigned lt_count(void) { return x2_test_count; }
u32 lt_addr(unsigned i) { return x2_tests[i].addr; }
u32 lt_len(unsigned i) { return x2_tests[i].len; }
const char *lt_text(unsigned i) { return x2_tests[i].text; }

/* 80-bit x87 values through guest bytes 0..9 */
void lt_st80(double v, u8 out[10]) {
    x2_st80(0, v);
    memcpy(out, x2_mem, 10);
}
double lt_ld80(const u8 in[10]) {
    memcpy(x2_mem, in, 10);
    return x2_ld80(0);
}

void lt_run(unsigned i, LtState *s) {
    X2Cpu c;
    memset(&c, 0, sizeof c);
    c.eax = s->regs[0]; c.ecx = s->regs[1]; c.edx = s->regs[2]; c.ebx = s->regs[3];
    c.esp = s->regs[4]; c.ebp = s->regs[5]; c.esi = s->regs[6]; c.edi = s->regs[7];
    c.eflags = s->eflags;
    c.fcw = 0x27F;
    c.mxcsr = 0x1F80;
    memcpy(c.xmm, s->xmm, sizeof s->xmm);
    for (int k = 0; k < 8; k++) {
        c.st[k] = s->st[k];
        memcpy(c.mm[k].b, s->mm[k], 8); /* MMX registers alias the x87 mantissas */
    }
    c.ftop = 0;
    x2_tests[i].fn(&c);
    u32 out[8] = {c.eax, c.ecx, c.edx, c.ebx, c.esp, c.ebp, c.esi, c.edi};
    memcpy(s->regs, out, sizeof out);
    s->eflags = c.eflags;
    memcpy(s->xmm, c.xmm, sizeof s->xmm);
    for (int k = 0; k < 8; k++) s->st[k] = c.st[k];
    s->ftop = c.ftop;
    s->fsw_c = c.fsw_c;
}
