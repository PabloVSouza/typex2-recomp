/* X2_EMBED(sym, "file"): the bytes of a file as `const unsigned char sym[]`, through the
 * assembler's .incbin (a C array of a 32 MB file takes the compiler minutes and gigabytes).
 * The symbol is global but hidden, so other objects of the same library or core can use it.
 * The path must use forward slashes; compile the file holding it without LTO. */
#pragma once

#if defined(__APPLE__)
#define X2_EMBED_ASM(sym, file)                                                                                        \
    ".const_data\n.globl _" #sym "\n.private_extern _" #sym "\n.p2align 4\n_" #sym ":\n.incbin \"" file "\"\n.text\n"
#elif defined(_WIN32)
#define X2_EMBED_ASM(sym, file)                                                                                        \
    ".section .rdata,\"dr\"\n.globl " #sym "\n.p2align 4\n" #sym ":\n.incbin \"" file "\"\n.text\n"
#else
#define X2_EMBED_ASM(sym, file)                                                                                        \
    ".section .rodata\n.globl " #sym "\n.hidden " #sym "\n.p2align 4\n" #sym ":\n.incbin \"" file "\"\n.text\n"
#endif

#define X2_EMBED(sym, file) __asm__(X2_EMBED_ASM(sym, file));
