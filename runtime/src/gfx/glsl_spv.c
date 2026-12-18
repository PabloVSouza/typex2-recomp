/* GLSL -> SPIR-V for the Vulkan backend (interface and scope: glsl_spv.h).
 *
 * Three steps over one source: a preprocessor that turns lines into tokens and expands macros, a
 * recursive-descent parser that builds statements and expressions, and a code generator that
 * types them and writes SPIR-V. Global declarations become SPIR-V globals as they are parsed;
 * functions other than main are kept as syntax and inlined at each call (x2's are one-liners);
 * main is generated when its body has been read. Values carry their precision as glslang
 * propagates it (the larger of the operands', constants not counting) so the same results get
 * RelaxedPrecision, which Mali turns into fp16 maths. */
#include "glsl_spv.h"

#include <ctype.h>
#include <locale.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- SPIR-V numbers -------------------------------------------------------------------- */
enum {
    OpExtInstImport = 11, OpExtInst = 12, OpMemoryModel = 14, OpEntryPoint = 15, OpExecutionMode = 16,
    OpCapability = 17, OpTypeVoid = 19, OpTypeBool, OpTypeInt, OpTypeFloat, OpTypeVector, OpTypeMatrix, OpTypeImage,
    OpTypeSampler, OpTypeSampledImage, OpTypeArray, OpTypeRuntimeArray, OpTypeStruct, OpTypePointer = 32,
    OpTypeFunction, OpConstantTrue = 41, OpConstantFalse, OpConstant, OpConstantComposite, OpFunction = 54,
    OpFunctionEnd = 56, OpVariable = 59, OpLoad = 61, OpStore, OpAccessChain = 65, OpDecorate = 71, OpMemberDecorate,
    OpVectorExtractDynamic = 77, OpVectorShuffle = 79, OpCompositeConstruct, OpCompositeExtract,
    OpImageSampleImplicitLod = 87, OpImageSampleExplicitLod, OpImageSampleDrefImplicitLod, OpImageSampleDrefExplicitLod,
    OpImageSampleProjImplicitLod, OpImageSampleProjExplicitLod, OpImageSampleProjDrefImplicitLod,
    OpImageSampleProjDrefExplicitLod, OpConvertFToU = 109, OpConvertFToS, OpConvertSToF, OpConvertUToF,
    OpBitcast = 124, OpSNegate = 126, OpFNegate, OpIAdd, OpFAdd, OpISub, OpFSub, OpIMul, OpFMul, OpUDiv, OpSDiv, OpFDiv,
    OpUMod, OpSRem, OpSMod, OpFRem, OpFMod, OpVectorTimesScalar, OpMatrixTimesScalar, OpVectorTimesMatrix,
    OpMatrixTimesVector, OpMatrixTimesMatrix, OpDot = 148, OpAny = 154, OpAll, OpLogicalEqual = 164, OpLogicalNotEqual,
    OpLogicalOr, OpLogicalAnd, OpLogicalNot, OpSelect, OpIEqual, OpINotEqual, OpUGreaterThan, OpSGreaterThan,
    OpUGreaterThanEqual, OpSGreaterThanEqual, OpULessThan, OpSLessThan, OpULessThanEqual, OpSLessThanEqual,
    OpFOrdEqual, OpFUnordEqual, OpFOrdNotEqual, OpFUnordNotEqual, OpFOrdLessThan, OpFUnordLessThan, OpFOrdGreaterThan,
    OpFUnordGreaterThan, OpFOrdLessThanEqual, OpFUnordLessThanEqual, OpFOrdGreaterThanEqual, OpFUnordGreaterThanEqual,
    OpShiftRightLogical = 194, OpShiftRightArithmetic, OpShiftLeftLogical, OpBitwiseOr, OpBitwiseXor, OpBitwiseAnd,
    OpNot, OpDPdx = 207, OpDPdy, OpFwidth, OpPhi = 245, OpLoopMerge, OpSelectionMerge, OpLabel, OpBranch,
    OpBranchConditional, OpKill = 252, OpReturn
};
enum { SC_UNIFORMCONSTANT = 0, SC_INPUT = 1, SC_UNIFORM = 2, SC_OUTPUT = 3, SC_FUNCTION = 7, SC_PUSHCONSTANT = 9,
       SC_STORAGEBUFFER = 12 };
enum { D_RELAXED = 0, D_BLOCK = 2, D_COLMAJOR = 5, D_ARRAYSTRIDE = 6, D_MATRIXSTRIDE = 7, D_BUILTIN = 11, D_FLAT = 14,
       D_NONWRITABLE = 24, D_LOCATION = 30, D_BINDING = 33, D_SET = 34, D_OFFSET = 35 };

/* ---- types and values ------------------------------------------------------------------ */
enum { B_VOID, B_BOOL, B_INT, B_UINT, B_FLOAT, B_SAMP, B_STRUCT };
enum { SD_2D, SD_CUBE, SD_3D, SD_2DSHADOW };
/* n: vector size (rows for a matrix), m: matrix columns (0: not a matrix), arr: array length
 * (-1: runtime-sized), st: block index for B_STRUCT */
typedef struct {
    uint8_t b, n, m, sd;
    int32_t arr, st;
} Type;
/* prec: 0 none (constants, booleans), 1 mediump, 2 highp */
typedef struct {
    uint32_t id;
    Type t;
    uint8_t prec, isk, und; /* und: precision taken from where the value is used (a one-argument constructor) */
    int pend;               /* und: the instructions to mark RelaxedPrecision once it is known (PNode list) */
    uint32_t k[4]; /* constant components when isk */
} Val;

static Type ty(int b, int n) {
    Type t = {0};
    t.b = (uint8_t)b;
    t.n = (uint8_t)n;
    return t;
}
static bool teq(Type a, Type b) {
    return a.b == b.b && a.n == b.n && a.m == b.m && a.sd == b.sd && a.arr == b.arr && a.st == b.st;
}
static Type elem(Type t) {
    t.arr = 0;
    return t;
}
/* a scalar or vector of bool / int / uint / float */
static bool isvec(Type t) { return !t.arr && !t.m && t.b >= B_BOOL && t.b <= B_FLOAT; }

/* ---- tokens ---------------------------------------------------------------------------- */
enum { T_EOF, T_ID, T_INT, T_UINT, T_FLOAT, T_P };
enum { P_INC = 256, P_DEC, P_LE, P_GE, P_EQ, P_NE, P_LAND, P_LOR, P_LXOR, P_SHL, P_SHR, P_ADDA, P_SUBA, P_MULA, P_DIVA,
       P_MODA, P_SHLA, P_SHRA, P_ANDA, P_ORA, P_XORA, P_PASTE };
typedef struct {
    uint8_t k, sp; /* sp: whitespace before it */
    int p, line, len;
    const char *s;
    uint32_t v;
} Tok;
typedef struct {
    Tok *t;
    int n, cap;
} TokV;
typedef struct Macro {
    const char *s;
    int len, np;
    bool fn, busy;
    Tok *pn; /* parameter names */
    Tok *body;
    int nbody;
    struct Macro *next;
} Macro;

/* ---- syntax ---------------------------------------------------------------------------- */
enum { N_LIT, N_ID, N_CALL, N_CTOR, N_FIELD, N_INDEX, N_UN, N_POST, N_BIN, N_ASSIGN, N_COND, N_COMMA, N_DECLR,
       S_EXPR, S_DECL, S_BLOCK, S_IF, S_FOR, S_WHILE, S_DO, S_BREAK, S_CONT, S_RET, S_DISCARD, S_EMPTY };
typedef struct Node Node;
struct Node {
    uint8_t k, prec;
    int op, line, len;
    const char *s;
    Type t;     /* literal, constructor and declarator type */
    uint32_t v; /* literal bits */
    Node *a, *b, *c, *d, *next; /* children; next links arguments, statements, declarators */
};
typedef struct {
    Type t;
    uint8_t prec, q; /* q: 0 in, 1 out, 2 inout */
    const char *s;
    int len;
} Param;
typedef struct Func {
    Type ret;
    uint8_t rprec;
    int np;
    Param p[8];
    Node *body;
    struct Func *next; /* overloads */
} Func;

enum { SK_VAR, SK_MEMBER, SK_FUNC };
typedef struct {
    const char *s;
    int len;
    uint8_t kind, prec, ro, lay; /* lay: 0 none, 1 std140, 2 std430 */
    uint32_t ptr, sc;
    Type t;
    int member;
    Func *fn;
} Sym;
typedef struct {
    const char *s;
    int len;
    Type t;
    uint8_t prec, ro;
} Member;
typedef struct {
    uint32_t tid;
    int nm, lay;
    Member m[32];
} Blk;

/* an lvalue: a pointer, access chain indices and a swizzle */
typedef struct {
    uint32_t base, sc;
    Type t; /* after the indices, before the swizzle */
    uint8_t prec, ro, lay;
    uint32_t idx[8];
    int ni, nswz;
    uint8_t swz[4];
} LV;

typedef struct {
    uint32_t *w;
    size_t n, cap;
} Buf;
typedef struct Arena {
    struct Arena *next;
    size_t used, cap;
    _Alignas(16) char data[];
} Arena;
typedef struct {
    Type t;
    int lay;
    uint32_t id;
} TyEnt;
typedef struct {
    uint32_t a, b, id;
} PairEnt;
typedef struct {
    uint32_t ty, opc, n, id;
    uint32_t w[4];
} KEnt;

typedef struct {
    jmp_buf jb;
    char *err;
    size_t errlen;
    bool frag;
    int line;
    Arena *arena;
    /* preprocessor and parser */
    Macro *macros;
    TokV out;
    int pos;
    /* SPIR-V */
    uint32_t bound, ext, main_id, entry;
    Buf deco, types, fvars, fbody;
    uint32_t iface[64];
    int niface;
    TyEnt *tys;
    int nty, capty;
    PairEnt *ptrs;
    int nptr, capptr;
    KEnt *ks;
    int nk, capk;
    Sym *syms;
    int nsym, capsym, nglob;
    Sym bsym[8]; /* gl_* built-ins, created at first use */
    int nbsym;
    Blk blk[8];
    struct {
        uint32_t id;
        int l, r;
    } *pn; /* trees of pending instruction ids */
    int npn, cappn;
    uint8_t *rx; /* ids already marked RelaxedPrecision */
    uint32_t rxcap;
    int nblk;
    uint8_t defprec_f, defprec_i;
    bool term, depth_written, have_main;
    uint32_t cur; /* current block label */
    struct {
        uint32_t brk, cont;
    } loops[16];
    int nloop, inl_depth, inl_lo, inl_hi;
} Ctx;

#if defined(__GNUC__) || defined(__clang__)
__attribute__((format(printf, 3, 4)))
#endif
static _Noreturn void
die(Ctx *c, int line, const char *fmt, ...) {
    va_list ap;
    int n = snprintf(c->err, c->errlen, "line %d: ", line ? line : c->line);
    va_start(ap, fmt);
    if (n >= 0 && (size_t)n < c->errlen) vsnprintf(c->err + n, c->errlen - (size_t)n, fmt, ap);
    va_end(ap);
    longjmp(c->jb, 1);
}

static void *alloc(Ctx *c, size_t n) {
    n = (n + 15) & ~(size_t)15;
    if (!c->arena || c->arena->used + n > c->arena->cap) {
        size_t cap = n > 65536 ? n : 65536;
        Arena *a = malloc(sizeof *a + cap);
        if (!a) die(c, 0, "out of memory");
        a->next = c->arena;
        a->used = 0;
        a->cap = cap;
        c->arena = a;
    }
    void *p = c->arena->data + c->arena->used;
    c->arena->used += n;
    memset(p, 0, n);
    return p;
}
static void *grow(Ctx *c, void *p, int *cap, int n, size_t elem) {
    if (n < *cap) return p;
    int nc = *cap ? *cap * 2 : 64;
    void *q = realloc(p, (size_t)nc * elem);
    if (!q) die(c, 0, "out of memory");
    *cap = nc;
    return q;
}

/* ---- words ----------------------------------------------------------------------------- */
static void w(Buf *b, uint32_t v) {
    if (b->n == b->cap) {
        size_t nc = b->cap ? b->cap * 2 : 256;
        uint32_t *q = realloc(b->w, nc * 4);
        if (!q) abort();
        b->w = q;
        b->cap = nc;
    }
    b->w[b->n++] = v;
}
static void ins(Buf *b, int op, int n, ...) {
    va_list ap;
    va_start(ap, n);
    w(b, (uint32_t)(n + 1) << 16 | (uint32_t)op);
    for (int i = 0; i < n; i++) w(b, va_arg(ap, uint32_t));
    va_end(ap);
}
/* a literal string operand: its words */
static void wstr(Buf *b, const char *s) {
    size_t n = strlen(s);
    for (size_t i = 0; i <= n; i += 4) {
        uint32_t v = 0;
        for (size_t j = 0; j < 4 && i + j < n; j++) v |= (uint32_t)(unsigned char)s[i + j] << (8 * j);
        w(b, v);
    }
}
static uint32_t strwords(const char *s) { return (uint32_t)(strlen(s) / 4 + 1); }
static uint32_t nid(Ctx *c) { return c->bound++; }

/* ---- lexer ----------------------------------------------------------------------------- */
static void tpush(Ctx *c, TokV *v, Tok t) {
    if (v->n == v->cap) {
        int nc = v->cap ? v->cap * 2 : 64;
        Tok *q = alloc(c, (size_t)nc * sizeof *q);
        if (v->n) memcpy(q, v->t, (size_t)v->n * sizeof *q);
        v->t = q;
        v->cap = nc;
    }
    v->t[v->n++] = t;
}
static bool idch(char ch) { return isalnum((unsigned char)ch) || ch == '_'; }
static bool tis(const Tok *t, const char *s) {
    return t->k == T_ID && t->len == (int)strlen(s) && !memcmp(t->s, s, (size_t)t->len);
}

/* a float literal as the C library reads it, whatever the locale's decimal point */
static float parse_float(const char *s, int len) {
    char buf[96];
    int n = 0;
    const char *dp = localeconv()->decimal_point;
    for (int i = 0; i < len && n < (int)sizeof buf - 8; i++) {
        if (s[i] == 'f' || s[i] == 'F') break;
        if (s[i] == '.' && dp && dp[0] && strcmp(dp, ".")) {
            for (const char *q = dp; *q && n < (int)sizeof buf - 8; q++) buf[n++] = *q;
        } else
            buf[n++] = s[i];
    }
    buf[n] = 0;
    return strtof(buf, NULL);
}

static void lex_line(Ctx *c, const char *p, const char *e, int line, TokV *out) {
    static const char *const ops3[] = {"<<=", ">>="};
    static const char *const ops2[] = {"++", "--", "<=", ">=", "==", "!=", "&&", "||", "^^", "<<", ">>",
                                       "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "##"};
    static const int ops2v[] = {P_INC, P_DEC, P_LE,  P_GE,  P_EQ,  P_NE,  P_LAND, P_LOR, P_LXOR, P_SHL,
                                P_SHR, P_ADDA, P_SUBA, P_MULA, P_DIVA, P_MODA, P_ANDA, P_ORA, P_XORA, P_PASTE};
    bool sp = true;
    while (p < e) {
        if (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\f' || *p == '\v') {
            p++;
            sp = true;
            continue;
        }
        Tok t = {0};
        t.line = line;
        t.s = p;
        t.sp = sp;
        sp = false;
        if (isalpha((unsigned char)*p) || *p == '_') {
            while (p < e && idch(*p)) p++;
            t.k = T_ID;
        } else if (isdigit((unsigned char)*p) || (*p == '.' && p + 1 < e && isdigit((unsigned char)p[1]))) {
            bool isf = false, isu = false;
            if (p[0] == '0' && p + 1 < e && (p[1] == 'x' || p[1] == 'X')) {
                p += 2;
                while (p < e && isxdigit((unsigned char)*p)) p++;
            } else {
                while (p < e && isdigit((unsigned char)*p)) p++;
                if (p < e && *p == '.') {
                    isf = true;
                    p++;
                    while (p < e && isdigit((unsigned char)*p)) p++;
                }
                if (p < e && (*p == 'e' || *p == 'E')) {
                    isf = true;
                    p++;
                    if (p < e && (*p == '+' || *p == '-')) p++;
                    while (p < e && isdigit((unsigned char)*p)) p++;
                }
            }
            if (p < e && (*p == 'f' || *p == 'F')) {
                isf = true;
                p++;
            } else if (!isf && p < e && (*p == 'u' || *p == 'U')) {
                isu = true;
                p++;
            }
            if (p < e && idch(*p)) die(c, line, "bad number");
            t.len = (int)(p - t.s);
            if (isf) {
                float f = parse_float(t.s, t.len);
                memcpy(&t.v, &f, 4);
                t.k = T_FLOAT;
            } else {
                char buf[32];
                int n = t.len - (isu ? 1 : 0);
                if (n >= (int)sizeof buf) die(c, line, "number too long");
                memcpy(buf, t.s, (size_t)n);
                buf[n] = 0;
                t.v = (uint32_t)strtoul(buf, NULL, 0);
                t.k = isu ? T_UINT : T_INT;
            }
            tpush(c, out, t);
            continue;
        } else {
            t.k = T_P;
            int got = 0;
            for (int i = 0; i < 2 && !got; i++)
                if (e - p >= 3 && !memcmp(p, ops3[i], 3)) {
                    t.p = i ? P_SHRA : P_SHLA;
                    got = 3;
                }
            for (int i = 0; i < 20 && !got; i++)
                if (e - p >= 2 && !memcmp(p, ops2[i], 2)) {
                    t.p = ops2v[i];
                    got = 2;
                }
            if (!got) {
                if (!strchr("+-*/%<>=!&|^~?:;,.()[]{}#", *p)) die(c, line, "unexpected character '%c'", *p);
                t.p = (unsigned char)*p;
                got = 1;
            }
            p += got;
        }
        t.len = (int)(p - t.s);
        tpush(c, out, t);
    }
}

/* ---- preprocessor ---------------------------------------------------------------------- */
static Macro *find_macro(Ctx *c, const Tok *t) {
    for (Macro *m = c->macros; m; m = m->next)
        if (m->len == t->len && !memcmp(m->s, t->s, (size_t)t->len)) return m;
    return NULL;
}

static void expand(Ctx *c, const Tok *in, int n, TokV *out) {
    for (int i = 0; i < n; i++) {
        const Tok *t = &in[i];
        Macro *m = t->k == T_ID ? find_macro(c, t) : NULL;
        if (!m || m->busy) {
            tpush(c, out, *t);
            continue;
        }
        if (!m->fn) {
            m->busy = true;
            expand(c, m->body, m->nbody, out);
            m->busy = false;
            continue;
        }
        if (i + 1 >= n || in[i + 1].k != T_P || in[i + 1].p != '(') {
            tpush(c, out, *t);
            continue;
        }
        /* arguments: token ranges split at top-level commas */
        int as[16], ae[16], na = 0, depth = 0, j = i + 2, start = j;
        for (;; j++) {
            if (j >= n) die(c, t->line, "unterminated arguments of macro %.*s", t->len, t->s);
            if (in[j].k == T_P && (in[j].p == '(' || in[j].p == '[')) depth++;
            else if (in[j].k == T_P && in[j].p == ']') depth--;
            else if (in[j].k == T_P && in[j].p == ')' && depth) depth--;
            else if (in[j].k == T_P && (in[j].p == ')' || (in[j].p == ',' && !depth))) {
                if (na == 16) die(c, t->line, "too many macro arguments");
                as[na] = start;
                ae[na++] = j;
                start = j + 1;
                if (in[j].p == ')') break;
            }
        }
        if (na == 1 && as[0] == ae[0] && m->np == 0) na = 0;
        if (na != m->np) die(c, t->line, "macro %.*s takes %d arguments", t->len, t->s, m->np);
        TokV ex[16];
        for (int a = 0; a < na; a++) {
            memset(&ex[a], 0, sizeof ex[a]);
            expand(c, in + as[a], ae[a] - as[a], &ex[a]);
        }
        TokV sub = {0};
        for (int b = 0; b < m->nbody; b++) {
            const Tok *bt = &m->body[b];
            int p = -1;
            for (int q = 0; bt->k == T_ID && q < m->np; q++)
                if (m->pn[q].len == bt->len && !memcmp(m->pn[q].s, bt->s, (size_t)bt->len)) p = q;
            if (bt->k == T_P && bt->p == P_PASTE) die(c, t->line, "## is not supported");
            if (p < 0) tpush(c, &sub, *bt);
            else
                for (int q = 0; q < ex[p].n; q++) tpush(c, &sub, ex[p].t[q]);
        }
        m->busy = true;
        expand(c, sub.t, sub.n, out);
        m->busy = false;
        i = j;
    }
}

/* #if expressions: integers, defined(), ! && || == != < > <= >= + - and parentheses */
typedef struct {
    Ctx *c;
    Tok *t;
    int n, i;
} PE;
static long pe_or(PE *e);
static long pe_unary(PE *e) {
    if (e->i >= e->n) die(e->c, 0, "bad #if expression");
    Tok *t = &e->t[e->i++];
    if (t->k == T_P && t->p == '!') return !pe_unary(e);
    if (t->k == T_P && t->p == '-') return -pe_unary(e);
    if (t->k == T_P && t->p == '(') {
        long v = pe_or(e);
        if (e->i >= e->n || e->t[e->i].p != ')') die(e->c, t->line, "missing ) in #if");
        e->i++;
        return v;
    }
    if (t->k == T_INT || t->k == T_UINT) return (long)t->v;
    if (t->k == T_ID) return 0;
    die(e->c, t->line, "bad #if expression");
}
static long pe_bin(PE *e, int lvl) {
    static const int ops[][4] = {{P_LOR}, {P_LAND}, {P_EQ, P_NE}, {'<', '>', P_LE, P_GE}, {'+', '-'}};
    if (lvl == 5) return pe_unary(e);
    long v = pe_bin(e, lvl + 1);
    for (;;) {
        if (e->i >= e->n || e->t[e->i].k != T_P) return v;
        int p = e->t[e->i].p, k = -1;
        for (int j = 0; j < 4; j++)
            if (ops[lvl][j] == p && p) k = p;
        if (k < 0) return v;
        e->i++;
        long r = pe_bin(e, lvl + 1);
        switch (k) {
            case P_LOR: v = v || r; break;
            case P_LAND: v = v && r; break;
            case P_EQ: v = v == r; break;
            case P_NE: v = v != r; break;
            case '<': v = v < r; break;
            case '>': v = v > r; break;
            case P_LE: v = v <= r; break;
            case P_GE: v = v >= r; break;
            case '+': v = v + r; break;
            default: v = v - r; break;
        }
    }
}
static long pe_or(PE *e) { return pe_bin(e, 0); }
static bool pp_if(Ctx *c, Tok *t, int n) {
    TokV d = {0}, x = {0};
    for (int i = 0; i < n; i++) {
        if (tis(&t[i], "defined")) {
            bool par = i + 1 < n && t[i + 1].k == T_P && t[i + 1].p == '(';
            int k = i + (par ? 2 : 1);
            if (k >= n || t[k].k != T_ID) die(c, t[i].line, "bad defined()");
            Tok one = t[i];
            one.k = T_INT;
            one.v = find_macro(c, &t[k]) != NULL;
            tpush(c, &d, one);
            i = k + (par ? 1 : 0);
        } else
            tpush(c, &d, t[i]);
    }
    expand(c, d.t, d.n, &x);
    PE e = {c, x.t, x.n, 0};
    long v = pe_or(&e);
    if (e.i != e.n) die(c, t->line, "bad #if expression");
    return v != 0;
}

static void preprocess(Ctx *c, const char *src) {
    /* comments become spaces, newlines kept */
    size_t n = strlen(src);
    char *s = alloc(c, n + 1);
    for (size_t i = 0; i < n;) {
        if (src[i] == '/' && src[i + 1] == '/') {
            while (i < n && src[i] != '\n') s[i++] = ' ';
        } else if (src[i] == '/' && src[i + 1] == '*') {
            s[i] = s[i + 1] = ' ';
            i += 2;
            while (i < n && !(src[i] == '*' && src[i + 1] == '/')) {
                s[i] = src[i] == '\n' ? '\n' : ' ';
                i++;
            }
            if (i < n) s[i] = s[i + 1] = ' ', i += 2;
        } else {
            s[i] = src[i];
            i++;
        }
    }
    struct {
        bool parent, taken, active;
    } cs[32];
    int ncs = 0, line = 0;
    bool on = true;
    for (const char *p = s; *p;) {
        const char *e = strchr(p, '\n');
        if (!e) e = p + strlen(p);
        line++;
        c->line = line;
        const char *q = p;
        while (q < e && (*q == ' ' || *q == '\t')) q++;
        if (q < e && *q == '#') {
            TokV d = {0};
            lex_line(c, q + 1, e, line, &d);
            Tok *t = d.t;
            int nt = d.n;
            if (!nt) goto next_line;
            if (tis(t, "ifdef") || tis(t, "ifndef") || tis(t, "if")) {
                if (ncs == 32) die(c, line, "#if nesting too deep");
                bool cond = false;
                if (on) {
                    if (tis(t, "if")) cond = pp_if(c, t + 1, nt - 1);
                    else {
                        if (nt < 2 || t[1].k != T_ID) die(c, line, "#ifdef needs a name");
                        cond = (find_macro(c, &t[1]) != NULL) == tis(t, "ifdef");
                    }
                }
                cs[ncs].parent = on;
                cs[ncs].taken = cs[ncs].active = cond;
                ncs++;
                on = on && cond;
            } else if (tis(t, "elif")) {
                if (!ncs) die(c, line, "#elif without #if");
                bool cond = false;
                if (cs[ncs - 1].parent && !cs[ncs - 1].taken) cond = pp_if(c, t + 1, nt - 1);
                cs[ncs - 1].active = cond;
                cs[ncs - 1].taken |= cond;
                on = cs[ncs - 1].parent && cond;
            } else if (tis(t, "else")) {
                if (!ncs) die(c, line, "#else without #if");
                cs[ncs - 1].active = !cs[ncs - 1].taken;
                cs[ncs - 1].taken = true;
                on = cs[ncs - 1].parent && cs[ncs - 1].active;
            } else if (tis(t, "endif")) {
                if (!ncs) die(c, line, "#endif without #if");
                on = cs[--ncs].parent;
            } else if (!on) {
            } else if (tis(t, "define")) {
                if (nt < 2 || t[1].k != T_ID) die(c, line, "#define needs a name");
                Macro *m = alloc(c, sizeof *m);
                m->s = t[1].s;
                m->len = t[1].len;
                int b = 2;
                if (nt > 2 && t[2].k == T_P && t[2].p == '(' && !t[2].sp) {
                    m->fn = true;
                    m->pn = alloc(c, 16 * sizeof(Tok));
                    b = 3;
                    while (b < nt && !(t[b].k == T_P && t[b].p == ')')) {
                        if (t[b].k == T_ID && m->np < 16) m->pn[m->np++] = t[b];
                        else if (!(t[b].k == T_P && t[b].p == ',')) die(c, line, "bad macro parameters");
                        b++;
                    }
                    if (b >= nt) die(c, line, "unterminated macro parameters");
                    b++;
                }
                m->body = t + b;
                m->nbody = nt - b;
                Macro **pp = &c->macros; /* a redefinition replaces the old one */
                while (*pp && !((*pp)->len == m->len && !memcmp((*pp)->s, m->s, (size_t)m->len))) pp = &(*pp)->next;
                if (*pp) {
                    m->next = (*pp)->next;
                    *pp = m;
                } else {
                    m->next = c->macros;
                    c->macros = m;
                }
            } else if (tis(t, "undef")) {
                if (nt < 2) die(c, line, "#undef needs a name");
                for (Macro **pp = &c->macros; *pp; pp = &(*pp)->next)
                    if ((*pp)->len == t[1].len && !memcmp((*pp)->s, t[1].s, (size_t)t[1].len)) {
                        *pp = (*pp)->next;
                        break;
                    }
            } else if (tis(t, "version")) {
                if (nt < 2 || t[1].v != 450) die(c, line, "only #version 450 is supported");
            } else if (tis(t, "extension") || tis(t, "pragma")) {
            } else if (tis(t, "error")) {
                die(c, line, "#error");
            } else
                die(c, line, "unknown directive #%.*s", t->len, t->s);
        } else if (on) {
            TokV l = {0};
            lex_line(c, p, e, line, &l);
            expand(c, l.t, l.n, &c->out);
        }
    next_line:
        p = *e ? e + 1 : e;
    }
    if (ncs) die(c, line, "unterminated #if");
    Tok eof = {0};
    eof.line = line;
    tpush(c, &c->out, eof);
}

/* ---- parser helpers -------------------------------------------------------------------- */
static Tok *peek(Ctx *c) { return &c->out.t[c->pos]; }
static Tok *peek2(Ctx *c) { return &c->out.t[c->pos + 1 < c->out.n ? c->pos + 1 : c->pos]; }
static Tok *next(Ctx *c) {
    Tok *t = &c->out.t[c->pos];
    c->line = t->line;
    if (t->k != T_EOF) c->pos++;
    return t;
}
static bool isp(const Tok *t, int p) { return t->k == T_P && t->p == p; }
static bool accept(Ctx *c, int p) {
    if (!isp(peek(c), p)) return false;
    next(c);
    return true;
}
static void expect(Ctx *c, int p) {
    Tok *t = peek(c);
    if (!isp(t, p)) {
        if (p < 256) die(c, t->line, "expected '%c' before '%.*s'", p, t->len, t->s);
        die(c, t->line, "syntax error before '%.*s'", t->len, t->s);
    }
    next(c);
}
static Tok *expect_id(Ctx *c) {
    Tok *t = next(c);
    if (t->k != T_ID) die(c, t->line, "name expected before '%.*s'", t->len, t->s);
    return t;
}
static Node *node(Ctx *c, int k) {
    Node *n = alloc(c, sizeof *n);
    n->k = (uint8_t)k;
    n->line = c->line;
    return n;
}

static bool type_name(const Tok *t, Type *out) {
    static const struct {
        const char *s;
        uint8_t b, n, m, sd;
    } names[] = {
        {"void", B_VOID, 1, 0, 0},       {"bool", B_BOOL, 1, 0, 0},         {"int", B_INT, 1, 0, 0},
        {"uint", B_UINT, 1, 0, 0},       {"float", B_FLOAT, 1, 0, 0},       {"vec2", B_FLOAT, 2, 0, 0},
        {"vec3", B_FLOAT, 3, 0, 0},      {"vec4", B_FLOAT, 4, 0, 0},        {"ivec2", B_INT, 2, 0, 0},
        {"ivec3", B_INT, 3, 0, 0},       {"ivec4", B_INT, 4, 0, 0},         {"uvec2", B_UINT, 2, 0, 0},
        {"uvec3", B_UINT, 3, 0, 0},      {"uvec4", B_UINT, 4, 0, 0},        {"bvec2", B_BOOL, 2, 0, 0},
        {"bvec3", B_BOOL, 3, 0, 0},      {"bvec4", B_BOOL, 4, 0, 0},        {"mat2", B_FLOAT, 2, 2, 0},
        {"mat3", B_FLOAT, 3, 3, 0},      {"mat4", B_FLOAT, 4, 4, 0},        {"sampler2D", B_SAMP, 1, 0, SD_2D},
        {"samplerCube", B_SAMP, 1, 0, SD_CUBE}, {"sampler3D", B_SAMP, 1, 0, SD_3D},
        {"sampler2DShadow", B_SAMP, 1, 0, SD_2DSHADOW},
    };
    if (t->k != T_ID) return false;
    for (size_t i = 0; i < sizeof names / sizeof *names; i++)
        if (tis(t, names[i].s)) {
            Type r = ty(names[i].b, names[i].n);
            r.m = names[i].m;
            r.sd = names[i].sd;
            *out = r;
            return true;
        }
    return false;
}
static int prec_kw(const Tok *t) {
    if (tis(t, "highp")) return 2;
    if (tis(t, "mediump") || tis(t, "lowp")) return 1;
    return 0;
}
/* the precision of a declaration: its qualifier, or the default for its type */
static uint8_t declprec(Ctx *c, Type t, int q) {
    if (t.b == B_FLOAT) return (uint8_t)(q ? q : c->defprec_f);
    if (t.b == B_INT || t.b == B_UINT) return (uint8_t)(q ? q : c->defprec_i);
    if (t.b == B_SAMP) return 2;
    return 0;
}
static int array_suffix(Ctx *c, bool allow_runtime) {
    if (!accept(c, '[')) return 0;
    if (allow_runtime && accept(c, ']')) return -1;
    Tok *t = next(c);
    if ((t->k != T_INT && t->k != T_UINT) || !t->v || t->v > 65536) die(c, t->line, "array size must be a number");
    expect(c, ']');
    return (int)t->v;
}

/* ---- expressions (syntax) -------------------------------------------------------------- */
static Node *expr(Ctx *c);
static Node *assign_expr(Ctx *c);

static Node *args(Ctx *c, Node *n) {
    Node **tail = &n->a;
    if (accept(c, ')')) return n;
    if (tis(peek(c), "void") && isp(peek2(c), ')')) {
        next(c);
        next(c);
        return n;
    }
    for (;;) {
        *tail = assign_expr(c);
        tail = &(*tail)->next;
        if (accept(c, ')')) return n;
        expect(c, ',');
    }
}
static Node *primary(Ctx *c) {
    Tok *t = next(c);
    Node *n;
    Type tt;
    switch (t->k) {
        case T_INT: case T_UINT: case T_FLOAT:
            n = node(c, N_LIT);
            n->t = ty(t->k == T_INT ? B_INT : t->k == T_UINT ? B_UINT : B_FLOAT, 1);
            n->v = t->v;
            return n;
        case T_ID:
            if (tis(t, "true") || tis(t, "false")) {
                n = node(c, N_LIT);
                n->t = ty(B_BOOL, 1);
                n->v = tis(t, "true");
                return n;
            }
            if (type_name(t, &tt)) {
                n = node(c, N_CTOR);
                n->t = tt;
                expect(c, '(');
                return args(c, n);
            }
            if (isp(peek(c), '(')) {
                n = node(c, N_CALL);
                n->s = t->s;
                n->len = t->len;
                next(c);
                return args(c, n);
            }
            n = node(c, N_ID);
            n->s = t->s;
            n->len = t->len;
            return n;
        case T_P:
            if (t->p == '(') {
                n = expr(c);
                expect(c, ')');
                return n;
            }
            break;
        default: break;
    }
    die(c, t->line, "unexpected '%.*s'", t->len, t->s);
}
static Node *postfix(Ctx *c) {
    Node *n = primary(c);
    for (;;) {
        if (accept(c, '[')) {
            Node *x = node(c, N_INDEX);
            x->a = n;
            x->b = expr(c);
            expect(c, ']');
            n = x;
        } else if (accept(c, '.')) {
            Tok *f = expect_id(c);
            Node *x = node(c, N_FIELD);
            x->a = n;
            x->s = f->s;
            x->len = f->len;
            n = x;
        } else if (isp(peek(c), P_INC) || isp(peek(c), P_DEC)) {
            Node *x = node(c, N_POST);
            x->op = next(c)->p;
            x->a = n;
            n = x;
        } else
            return n;
    }
}
static Node *unary(Ctx *c) {
    Tok *t = peek(c);
    if (t->k == T_P && (t->p == '-' || t->p == '+' || t->p == '!' || t->p == '~' || t->p == P_INC || t->p == P_DEC)) {
        next(c);
        Node *n = node(c, N_UN);
        n->op = t->p;
        n->a = unary(c);
        return n;
    }
    return postfix(c);
}
static int binprec(const Tok *t) {
    if (t->k != T_P) return 0;
    switch (t->p) {
        case P_LOR: return 1;
        case P_LXOR: return 2;
        case P_LAND: return 3;
        case '|': return 4;
        case '^': return 5;
        case '&': return 6;
        case P_EQ: case P_NE: return 7;
        case '<': case '>': case P_LE: case P_GE: return 8;
        case P_SHL: case P_SHR: return 9;
        case '+': case '-': return 10;
        case '*': case '/': case '%': return 11;
        default: return 0;
    }
}
static Node *binary(Ctx *c, int minp) {
    Node *l = unary(c);
    for (;;) {
        int p = binprec(peek(c));
        if (!p || p < minp) return l;
        Node *n = node(c, N_BIN);
        n->op = next(c)->p;
        n->a = l;
        n->b = binary(c, p + 1);
        l = n;
    }
}
static Node *cond_expr(Ctx *c) {
    Node *n = binary(c, 1);
    if (!accept(c, '?')) return n;
    Node *x = node(c, N_COND);
    x->a = n;
    x->b = expr(c);
    expect(c, ':');
    x->c = assign_expr(c);
    return x;
}
static bool is_assign_op(int p) {
    return p == '=' || p == P_ADDA || p == P_SUBA || p == P_MULA || p == P_DIVA || p == P_MODA || p == P_SHLA ||
           p == P_SHRA || p == P_ANDA || p == P_ORA || p == P_XORA;
}
static Node *assign_expr(Ctx *c) {
    Node *n = cond_expr(c);
    Tok *t = peek(c);
    if (t->k != T_P || !is_assign_op(t->p)) return n;
    next(c);
    Node *x = node(c, N_ASSIGN);
    x->op = t->p;
    x->a = n;
    x->b = assign_expr(c);
    return x;
}
static Node *expr(Ctx *c) {
    Node *n = assign_expr(c);
    while (accept(c, ',')) {
        Node *x = node(c, N_COMMA);
        x->a = n;
        x->b = assign_expr(c);
        n = x;
    }
    return n;
}

/* ---- statements (syntax) --------------------------------------------------------------- */
static Node *statement(Ctx *c);
static bool decl_start(Ctx *c) {
    Type t;
    Tok *k = peek(c);
    return type_name(k, &t) || tis(k, "const") || prec_kw(k);
}
static Node *declaration(Ctx *c) {
    Node *n = node(c, S_DECL);
    int pq = 0;
    for (;;) {
        Tok *k = peek(c);
        if (tis(k, "const")) next(c);
        else if (prec_kw(k)) pq = prec_kw(next(c));
        else break;
    }
    Type t;
    Tok *tn = next(c);
    if (!type_name(tn, &t) || t.b == B_VOID || t.b == B_SAMP) die(c, tn->line, "bad local type '%.*s'", tn->len, tn->s);
    Node **tail = &n->a;
    do {
        Tok *name = expect_id(c);
        Node *d = node(c, N_DECLR);
        d->s = name->s;
        d->len = name->len;
        d->t = t;
        d->t.arr = array_suffix(c, false);
        d->prec = declprec(c, t, pq);
        if (accept(c, '=')) d->b = assign_expr(c);
        *tail = d;
        tail = &d->next;
    } while (accept(c, ','));
    expect(c, ';');
    return n;
}
static Node *block(Ctx *c) {
    Node *n = node(c, S_BLOCK);
    Node **tail = &n->a;
    while (!accept(c, '}')) {
        if (peek(c)->k == T_EOF) die(c, 0, "missing }");
        *tail = statement(c);
        tail = &(*tail)->next;
    }
    return n;
}
static Node *statement(Ctx *c) {
    Tok *t = peek(c);
    Node *n;
    if (accept(c, '{')) return block(c);
    if (accept(c, ';')) return node(c, S_EMPTY);
    if (tis(t, "if")) {
        next(c);
        n = node(c, S_IF);
        expect(c, '(');
        n->a = expr(c);
        expect(c, ')');
        n->b = statement(c);
        if (tis(peek(c), "else")) {
            next(c);
            n->c = statement(c);
        }
        return n;
    }
    if (tis(t, "for")) {
        next(c);
        n = node(c, S_FOR);
        expect(c, '(');
        if (!accept(c, ';')) {
            if (decl_start(c)) n->a = declaration(c);
            else {
                n->a = node(c, S_EXPR);
                n->a->a = expr(c);
                expect(c, ';');
            }
        }
        if (!isp(peek(c), ';')) n->b = expr(c);
        expect(c, ';');
        if (!isp(peek(c), ')')) n->c = expr(c);
        expect(c, ')');
        n->d = statement(c);
        return n;
    }
    if (tis(t, "while")) {
        next(c);
        n = node(c, S_WHILE);
        expect(c, '(');
        n->b = expr(c);
        expect(c, ')');
        n->d = statement(c);
        return n;
    }
    if (tis(t, "do")) {
        next(c);
        n = node(c, S_DO);
        n->d = statement(c);
        if (!tis(next(c), "while")) die(c, 0, "do without while");
        expect(c, '(');
        n->b = expr(c);
        expect(c, ')');
        expect(c, ';');
        return n;
    }
    if (tis(t, "break") || tis(t, "continue") || tis(t, "discard")) {
        next(c);
        n = node(c, tis(t, "break") ? S_BREAK : tis(t, "continue") ? S_CONT : S_DISCARD);
        expect(c, ';');
        return n;
    }
    if (tis(t, "return")) {
        next(c);
        n = node(c, S_RET);
        if (!isp(peek(c), ';')) n->a = expr(c);
        expect(c, ';');
        return n;
    }
    if (decl_start(c)) return declaration(c);
    n = node(c, S_EXPR);
    n->a = expr(c);
    expect(c, ';');
    return n;
}

/* ---- type, pointer and constant tables ------------------------------------------------- */
static uint32_t kscal(Ctx *c, int b, uint32_t bits);
static void lay_of(Type t, int lay, uint32_t *size, uint32_t *align) {
    if (t.arr) {
        uint32_t es, ea;
        lay_of(elem(t), lay, &es, &ea);
        if (lay == 1) ea = (ea + 15) & ~15u;
        uint32_t stride = (es + ea - 1) / ea * ea;
        *align = ea;
        *size = stride * (uint32_t)(t.arr > 0 ? t.arr : 1);
        return;
    }
    if (t.m) {
        uint32_t cs, ca;
        lay_of(ty(B_FLOAT, t.n), lay, &cs, &ca);
        if (lay == 1) ca = (ca + 15) & ~15u;
        *align = ca;
        *size = (cs + ca - 1) / ca * ca * t.m;
        return;
    }
    *size = 4u * t.n;
    *align = t.n == 1 ? 4 : t.n == 2 ? 8 : 16;
}
static uint32_t stride_of(Type t, int lay) { /* of an array, or of a matrix's columns */
    uint32_t s, a;
    lay_of(t.arr ? elem(t) : ty(B_FLOAT, t.n), lay, &s, &a);
    if (lay == 1) a = (a + 15) & ~15u;
    return (s + a - 1) / a * a;
}

static uint32_t tid(Ctx *c, Type t, int lay) {
    if (!t.arr) lay = 0; /* only arrays carry a layout (their stride) */
    if (t.b == B_STRUCT && !t.arr) return c->blk[t.st].tid;
    for (int i = 0; i < c->nty; i++)
        if (teq(c->tys[i].t, t) && c->tys[i].lay == lay) return c->tys[i].id;
    uint32_t id;
    if (t.arr) {
        uint32_t e = tid(c, elem(t), lay);
        if (t.arr > 0) {
            uint32_t len = kscal(c, B_UINT, (uint32_t)t.arr);
            id = nid(c);
            ins(&c->types, OpTypeArray, 3, id, e, len);
        } else {
            id = nid(c);
            ins(&c->types, OpTypeRuntimeArray, 2, id, e);
        }
        if (lay) ins(&c->deco, OpDecorate, 3, id, D_ARRAYSTRIDE, stride_of(t, lay));
    } else if (t.m) {
        uint32_t col = tid(c, ty(B_FLOAT, t.n), 0);
        id = nid(c);
        ins(&c->types, OpTypeMatrix, 3, id, col, (uint32_t)t.m);
    } else if (t.n > 1) {
        uint32_t s = tid(c, ty(t.b, 1), 0);
        id = nid(c);
        ins(&c->types, OpTypeVector, 3, id, s, (uint32_t)t.n);
    } else if (t.b == B_SAMP) {
        uint32_t f = tid(c, ty(B_FLOAT, 1), 0), img = nid(c);
        static const uint32_t dims[] = {1, 3, 2, 1}; /* 2D, Cube, 3D, 2D */
        ins(&c->types, OpTypeImage, 8, img, f, dims[t.sd], t.sd == SD_2DSHADOW ? 1u : 0u, 0u, 0u, 1u, 0u);
        id = nid(c);
        ins(&c->types, OpTypeSampledImage, 2, id, img);
    } else {
        id = nid(c);
        switch (t.b) {
            case B_VOID: ins(&c->types, OpTypeVoid, 1, id); break;
            case B_BOOL: ins(&c->types, OpTypeBool, 1, id); break;
            case B_INT: ins(&c->types, OpTypeInt, 3, id, 32u, 1u); break;
            case B_UINT: ins(&c->types, OpTypeInt, 3, id, 32u, 0u); break;
            default: ins(&c->types, OpTypeFloat, 2, id, 32u); break;
        }
    }
    c->tys = grow(c, c->tys, &c->capty, c->nty, sizeof *c->tys);
    c->tys[c->nty].t = t;
    c->tys[c->nty].lay = lay;
    c->tys[c->nty++].id = id;
    return id;
}
static uint32_t ptid(Ctx *c, uint32_t sc, uint32_t pointee) {
    for (int i = 0; i < c->nptr; i++)
        if (c->ptrs[i].a == sc && c->ptrs[i].b == pointee) return c->ptrs[i].id;
    uint32_t id = nid(c);
    ins(&c->types, OpTypePointer, 3, id, sc, pointee);
    c->ptrs = grow(c, c->ptrs, &c->capptr, c->nptr, sizeof *c->ptrs);
    c->ptrs[c->nptr].a = sc;
    c->ptrs[c->nptr].b = pointee;
    c->ptrs[c->nptr++].id = id;
    return id;
}
static uint32_t kraw(Ctx *c, uint32_t tyid, int opc, int n, const uint32_t *v) {
    for (int i = 0; i < c->nk; i++) {
        KEnt *k = &c->ks[i];
        if (k->ty == tyid && k->opc == (uint32_t)opc && k->n == (uint32_t)n && !memcmp(k->w, v, (size_t)n * 4))
            return k->id;
    }
    uint32_t id = nid(c);
    w(&c->types, (uint32_t)(n + 3) << 16 | (uint32_t)opc);
    w(&c->types, tyid);
    w(&c->types, id);
    for (int i = 0; i < n; i++) w(&c->types, v[i]);
    c->ks = grow(c, c->ks, &c->capk, c->nk, sizeof *c->ks);
    KEnt *k = &c->ks[c->nk++];
    k->ty = tyid;
    k->opc = (uint32_t)opc;
    k->n = (uint32_t)n;
    memcpy(k->w, v, (size_t)n * 4);
    k->id = id;
    return id;
}
static uint32_t kscal(Ctx *c, int b, uint32_t bits) {
    uint32_t t = tid(c, ty(b, 1), 0);
    if (b == B_BOOL) return kraw(c, t, bits ? OpConstantTrue : OpConstantFalse, 0, NULL);
    return kraw(c, t, OpConstant, 1, &bits);
}
static uint32_t kint(Ctx *c, int v) { return kscal(c, B_INT, (uint32_t)v); }
static Val kv(Ctx *c, Type t, const uint32_t *k) {
    Val v;
    memset(&v, 0, sizeof v);
    v.t = t;
    v.isk = 1;
    memcpy(v.k, k, (size_t)t.n * 4);
    if (t.n == 1) v.id = kscal(c, t.b, k[0]);
    else {
        uint32_t ids[4];
        for (int i = 0; i < t.n; i++) ids[i] = kscal(c, t.b, k[i]);
        v.id = kraw(c, tid(c, t, 0), OpConstantComposite, t.n, ids);
    }
    return v;
}
static Val ksplat(Ctx *c, Type t, uint32_t bits) {
    uint32_t k[4] = {bits, bits, bits, bits};
    return kv(c, t, k);
}
static uint32_t fbits(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static float bitsf(uint32_t u) {
    float f;
    memcpy(&f, &u, 4);
    return f;
}

/* ---- code emission --------------------------------------------------------------------- */
static void label(Ctx *c, uint32_t id) {
    ins(&c->fbody, OpLabel, 1, id);
    c->cur = id;
    c->term = false;
}
/* the function body, in a fresh (unreachable) block when the last one was terminated */
static Buf *fb(Ctx *c) {
    if (c->term) label(c, nid(c));
    return &c->fbody;
}
static void relax_id(Ctx *c, uint32_t id) {
    if (id >= c->rxcap) {
        uint32_t nc = c->rxcap ? c->rxcap : 1024;
        while (nc <= id) nc *= 2;
        uint8_t *q = realloc(c->rx, nc);
        if (!q) die(c, 0, "out of memory");
        memset(q + c->rxcap, 0, nc - c->rxcap);
        c->rx = q;
        c->rxcap = nc;
    }
    if (c->rx[id]) return;
    c->rx[id] = 1;
    ins(&c->deco, OpDecorate, 2, id, D_RELAXED);
}
static bool numeric(Type t) { return t.b == B_FLOAT || t.b == B_INT || t.b == B_UINT; }
static void relax(Ctx *c, uint32_t id, Type t, uint8_t prec) {
    if (prec == 1 && numeric(t)) relax_id(c, id);
}
static Val emitv(Ctx *c, int opc, Type t, uint8_t prec, int n, const uint32_t *a) {
    uint32_t tyid = tid(c, t, 0);
    Buf *b = fb(c);
    uint32_t id = nid(c);
    w(b, (uint32_t)(n + 3) << 16 | (uint32_t)opc);
    w(b, tyid);
    w(b, id);
    for (int i = 0; i < n; i++) w(b, a[i]);
    relax(c, id, t, prec);
    Val v;
    memset(&v, 0, sizeof v);
    v.id = id;
    v.t = t;
    v.prec = prec;
    return v;
}
static uint32_t fvar(Ctx *c, Type t, uint8_t prec) {
    uint32_t p = ptid(c, SC_FUNCTION, tid(c, t, 0)), id = nid(c);
    ins(&c->fvars, OpVariable, 3, p, id, SC_FUNCTION);
    relax(c, id, t, prec);
    return id;
}

/* Precision as glslang propagates it: an operation takes the highest precision of its operands, constants not
 * counting. A one-argument constructor has none of its own (vec4(highp x) is not highp): its precision comes from
 * where the value is used, the other operands or the variable it is stored to. Until then the value is
 * undetermined and the instructions made from it wait in a tree (pn), marked RelaxedPrecision if it settles at
 * mediump. */
static int pcons(Ctx *c, uint32_t id, int l, int r) {
    if (!id && (!l || !r)) return l ? l : r;
    c->pn = grow(c, c->pn, &c->cappn, c->npn, sizeof *c->pn);
    c->pn[c->npn].id = id;
    c->pn[c->npn].l = l;
    c->pn[c->npn].r = r;
    return ++c->npn;
}
static void pmark(Ctx *c, int p) {
    while (p) {
        if (c->pn[p - 1].id) relax_id(c, c->pn[p - 1].id);
        pmark(c, c->pn[p - 1].r);
        p = c->pn[p - 1].l;
    }
}
/* v with its precision settled at p (0: the default for its type) */
static Val settle(Ctx *c, Val v, uint8_t p) {
    if (!v.und) return v;
    if (!p) p = declprec(c, v.t, 0);
    if (p == 1) pmark(c, v.pend);
    v.und = 0;
    v.pend = 0;
    v.prec = p;
    return v;
}
/* the precision of an operation on v[0..n): undetermined operands settle at it; when there is none to settle at,
 * *und tells the result is undetermined too and *pend holds the operands' waiting instructions */
static uint8_t opprec(Ctx *c, Val *v, int n, bool *und, int *pend) {
    uint8_t p = 0;
    *und = false;
    *pend = 0;
    for (int i = 0; i < n; i++)
        if (v[i].und) *und = true;
        else if (!v[i].isk && v[i].prec > p) p = v[i].prec;
    if (p) {
        for (int i = 0; i < n; i++) v[i] = settle(c, v[i], p);
        *und = false;
    } else
        for (int i = 0; i < n; i++)
            if (v[i].und) *pend = pcons(c, 0, *pend, v[i].pend);
    return p;
}
static Val fin(Ctx *c, Val r, bool und, int pend) {
    if (!und || r.isk) return r;
    r.und = 1;
    r.prec = 0;
    r.pend = pcons(c, numeric(r.t) ? r.id : 0, pend, 0);
    return r;
}
/* an operation on operands v[0..n) that were already converted and sized */
static Val opn(Ctx *c, int opc, Type t, Val *v, int n, const uint32_t *pre, int npre) {
    bool und;
    int pend;
    uint8_t p = opprec(c, v, n, &und, &pend);
    uint32_t a[8];
    for (int i = 0; i < npre; i++) a[i] = pre[i];
    for (int i = 0; i < n; i++) a[npre + i] = v[i].id;
    return fin(c, emitv(c, opc, t, p, npre + n, a), und, pend);
}
static Val op2(Ctx *c, int opc, Type t, Val a, Val b) {
    Val v[2] = {a, b};
    return opn(c, opc, t, v, 2, NULL, 0);
}
static Val op1(Ctx *c, int opc, Type t, Val a) { return opn(c, opc, t, &a, 1, NULL, 0); }
/* an operation with a boolean result: no precision of its own, its operands settle at their own */
static Val opb(Ctx *c, int opc, Type t, Val a, Val b) {
    a = settle(c, a, 0);
    b = settle(c, b, 0);
    uint32_t ab[2] = {a.id, b.id};
    return emitv(c, opc, t, 0, 2, ab);
}
/* a one-argument constructor's result: undetermined, with `id` (when not 0) waiting for its precision */
static Val unprec(Ctx *c, Val v, uint32_t id) {
    if (v.isk) return v;
    v.pend = pcons(c, id, v.und ? v.pend : 0, 0);
    v.und = 1;
    v.prec = 0;
    return v;
}

static uint32_t kconv(uint32_t v, int from, int to) {
    float f = bitsf(v);
    switch (from) {
        case B_FLOAT:
            if (to == B_BOOL) return f != 0.0f;
            if (to == B_INT) return f != f ? 0 : f >= 2147483647.0f ? 0x7fffffffu : f <= -2147483648.0f ? 0x80000000u : (uint32_t)(int32_t)f;
            return f != f || f <= 0.0f ? 0 : f >= 4294967295.0f ? 0xffffffffu : (uint32_t)f;
        case B_INT:
            if (to == B_FLOAT) return fbits((float)(int32_t)v);
            if (to == B_BOOL) return v != 0;
            return v;
        case B_UINT:
            if (to == B_FLOAT) return fbits((float)v);
            if (to == B_BOOL) return v != 0;
            return v;
        default: /* bool */
            return to == B_FLOAT ? (v ? 0x3f800000u : 0) : v ? 1 : 0;
    }
}
/* a scalar or vector converted to another component type */
static Val cvt(Ctx *c, Val v, int b) {
    if (v.t.b == b) return v;
    if (!isvec(v.t)) die(c, 0, "cannot convert this value");
    Type t = v.t;
    t.b = (uint8_t)b;
    if (v.isk) {
        uint32_t k[4];
        for (int i = 0; i < t.n; i++) k[i] = kconv(v.k[i], v.t.b, b);
        return kv(c, t, k);
    }
    if (b == B_BOOL) {
        v = settle(c, v, 0);
        Type z = v.t;
        Val zero = ksplat(c, z, 0);
        uint32_t a[2] = {v.id, zero.id};
        return emitv(c, v.t.b == B_FLOAT ? OpFUnordNotEqual : OpINotEqual, t, 0, 2, a);
    }
    if (v.t.b == B_BOOL) {
        Val one = ksplat(c, t, b == B_FLOAT ? 0x3f800000u : 1), zero = ksplat(c, t, 0);
        uint32_t a[3] = {v.id, one.id, zero.id};
        return emitv(c, OpSelect, t, 0, 3, a);
    }
    int opc = v.t.b == B_FLOAT ? (b == B_INT ? OpConvertFToS : OpConvertFToU)
              : b == B_FLOAT   ? (v.t.b == B_INT ? OpConvertSToF : OpConvertUToF)
                               : OpBitcast;
    return op1(c, opc, t, v);
}
static Val splat(Ctx *c, Val v, int n) {
    if (v.t.n == n) return v;
    if (v.t.n != 1 || !isvec(v.t)) die(c, 0, "vector size mismatch");
    Type t = v.t;
    t.n = (uint8_t)n;
    if (v.isk) return ksplat(c, t, v.k[0]);
    uint32_t a[4] = {v.id, v.id, v.id, v.id};
    Val r = emitv(c, OpCompositeConstruct, t, 0, n, a);
    r.prec = v.und ? 0 : v.prec;
    return fin(c, r, v.und, v.pend);
}
static Val extract(Ctx *c, Val v, int i) {
    if (v.t.n == 1 && !v.t.m) return v;
    Type t = v.t.m ? ty(B_FLOAT, v.t.n) : ty(v.t.b, 1);
    if (v.isk) return kv(c, t, &v.k[i]);
    uint32_t a[2] = {v.id, (uint32_t)i};
    return fin(c, emitv(c, OpCompositeExtract, t, v.und ? 0 : v.prec, 2, a), v.und, v.pend);
}
static Val shuffle(Ctx *c, Val v, const uint8_t *s, int n) {
    if (v.t.n == 1) { /* a scalar's .x / .xx */
        for (int i = 0; i < n; i++)
            if (s[i]) die(c, 0, "bad swizzle of a scalar");
        return splat(c, v, n);
    }
    if (n == 1) return extract(c, v, s[0]);
    bool same = n == v.t.n;
    for (int i = 0; i < n && same; i++) same = s[i] == i;
    if (same) return v;
    Type t = v.t;
    t.n = (uint8_t)n;
    if (v.isk) {
        uint32_t k[4];
        for (int i = 0; i < n; i++) k[i] = v.k[s[i]];
        return kv(c, t, k);
    }
    uint32_t a[6] = {v.id, v.id};
    for (int i = 0; i < n; i++) a[2 + i] = s[i];
    return fin(c, emitv(c, OpVectorShuffle, t, v.und ? 0 : v.prec, 2 + n, a), v.und, v.pend);
}
static int parse_swz(const char *s, int len, uint8_t *o) {
    static const char *const sets[] = {"xyzw", "rgba", "stpq"};
    if (len < 1 || len > 4) return 0;
    for (int k = 0; k < 3; k++) {
        int i = 0;
        for (; i < len; i++) {
            const char *p = strchr(sets[k], s[i]);
            if (!p || !s[i]) break;
            o[i] = (uint8_t)(p - sets[k]);
        }
        if (i == len) return len;
    }
    return 0;
}

/* ---- symbols --------------------------------------------------------------------------- */
static Sym *addsym(Ctx *c, const char *s, int len) {
    c->syms = grow(c, c->syms, &c->capsym, c->nsym, sizeof *c->syms);
    Sym *y = &c->syms[c->nsym++];
    memset(y, 0, sizeof *y);
    y->s = s;
    y->len = len;
    return y;
}
static Sym *builtin_var(Ctx *c, const char *s, int len);
static Sym *lookup(Ctx *c, const char *s, int len) {
    for (int i = c->nsym - 1; i >= 0; i--) {
        if (i < c->inl_hi && i >= c->inl_lo) { /* an inlined function sees no local of its caller */
            i = c->inl_lo;
            continue;
        }
        if (c->syms[i].len == len && !memcmp(c->syms[i].s, s, (size_t)len)) return &c->syms[i];
    }
    return builtin_var(c, s, len);
}
static void add_iface(Ctx *c, uint32_t id) {
    if (c->niface == 64) die(c, 0, "too many inputs and outputs");
    c->iface[c->niface++] = id;
}
static uint32_t gvar(Ctx *c, Type t, uint32_t sc) {
    uint32_t p = ptid(c, sc, tid(c, t, 0)), id = nid(c);
    ins(&c->types, OpVariable, 3, p, id, sc);
    return id;
}
static Sym *builtin_var(Ctx *c, const char *s, int len) {
    static const struct {
        const char *s;
        int8_t frag; /* 1 fragment, 0 vertex */
        uint8_t b, n, sc, bi;
    } tab[] = {
        {"gl_FragCoord", 1, B_FLOAT, 4, SC_INPUT, 15},   {"gl_FrontFacing", 1, B_BOOL, 1, SC_INPUT, 17},
        {"gl_FragDepth", 1, B_FLOAT, 1, SC_OUTPUT, 22},  {"gl_Position", 0, B_FLOAT, 4, SC_OUTPUT, 0},
        {"gl_PointSize", 0, B_FLOAT, 1, SC_OUTPUT, 1},   {"gl_VertexIndex", 0, B_INT, 1, SC_INPUT, 42},
        {"gl_InstanceIndex", 0, B_INT, 1, SC_INPUT, 43},
    };
    for (int i = 0; i < c->nbsym; i++)
        if (c->bsym[i].len == len && !memcmp(c->bsym[i].s, s, (size_t)len)) return &c->bsym[i];
    for (size_t i = 0; i < sizeof tab / sizeof *tab; i++) {
        if ((int)strlen(tab[i].s) != len || memcmp(tab[i].s, s, (size_t)len)) continue;
        if (tab[i].frag != c->frag) return NULL;
        Sym *y = &c->bsym[c->nbsym++];
        memset(y, 0, sizeof *y);
        y->s = tab[i].s;
        y->len = len;
        y->t = ty(tab[i].b, tab[i].n);
        y->sc = tab[i].sc;
        y->ro = tab[i].sc == SC_INPUT;
        y->prec = declprec(c, y->t, 0);
        y->ptr = gvar(c, y->t, y->sc);
        ins(&c->deco, OpDecorate, 3, y->ptr, D_BUILTIN, (uint32_t)tab[i].bi);
        relax(c, y->ptr, y->t, y->prec);
        add_iface(c, y->ptr);
        if (tab[i].bi == 22) c->depth_written = true;
        return y;
    }
    return NULL;
}

/* ---- lvalues --------------------------------------------------------------------------- */
static Val ex(Ctx *c, Node *n);
static bool lval(Ctx *c, Node *n, LV *l) {
    switch (n->k) {
        case N_ID: {
            Sym *y = lookup(c, n->s, n->len);
            if (!y) die(c, n->line, "'%.*s' is not declared", n->len, n->s);
            if (y->kind == SK_FUNC) die(c, n->line, "'%.*s' is a function", n->len, n->s);
            memset(l, 0, sizeof *l);
            l->base = y->ptr;
            l->sc = y->sc;
            l->t = y->t;
            l->prec = y->prec;
            l->ro = y->ro;
            l->lay = y->lay;
            if (y->kind == SK_MEMBER) l->idx[l->ni++] = kint(c, y->member);
            return true;
        }
        case N_FIELD: {
            if (!lval(c, n->a, l)) return false;
            uint8_t s[4];
            if (l->nswz) {
                int k = parse_swz(n->s, n->len, s);
                if (!k) die(c, n->line, "bad swizzle .%.*s", n->len, n->s);
                for (int i = 0; i < k; i++) {
                    if (s[i] >= l->nswz) die(c, n->line, "bad swizzle .%.*s", n->len, n->s);
                    s[i] = l->swz[s[i]];
                }
                memcpy(l->swz, s, 4);
                l->nswz = k;
                return true;
            }
            if (l->t.b == B_STRUCT && !l->t.arr) {
                Blk *bk = &c->blk[l->t.st];
                for (int i = 0; i < bk->nm; i++)
                    if (bk->m[i].len == n->len && !memcmp(bk->m[i].s, n->s, (size_t)n->len)) {
                        if (l->ni == 8) die(c, n->line, "access too deep");
                        l->idx[l->ni++] = kint(c, i);
                        l->t = bk->m[i].t;
                        l->prec = bk->m[i].prec;
                        l->ro |= bk->m[i].ro;
                        return true;
                    }
                die(c, n->line, "no member %.*s", n->len, n->s);
            }
            if (!isvec(l->t)) die(c, n->line, "bad field .%.*s", n->len, n->s);
            int k = parse_swz(n->s, n->len, s);
            if (!k) die(c, n->line, "bad swizzle .%.*s", n->len, n->s);
            for (int i = 0; i < k; i++)
                if (s[i] >= l->t.n) die(c, n->line, "swizzle .%.*s out of range", n->len, n->s);
            memcpy(l->swz, s, 4);
            l->nswz = k;
            return true;
        }
        case N_INDEX: {
            if (!lval(c, n->a, l)) return false;
            if (l->nswz) die(c, n->line, "indexing a swizzle");
            Val i = ex(c, n->b);
            if ((i.t.b != B_INT && i.t.b != B_UINT) || !isvec(i.t) || i.t.n != 1)
                die(c, n->line, "index must be an integer");
            if (l->t.arr) l->t = elem(l->t);
            else if (l->t.m) l->t = ty(B_FLOAT, l->t.n);
            else if (isvec(l->t) && l->t.n > 1) l->t.n = 1;
            else die(c, n->line, "indexing a value that is not an array");
            if (l->ni == 8) die(c, n->line, "access too deep");
            l->idx[l->ni++] = i.id;
            return true;
        }
        default: return false;
    }
}
static uint32_t chain(Ctx *c, LV *l, Type t, uint32_t extra) {
    if (!l->ni && !extra) return l->base;
    uint32_t p = ptid(c, l->sc, tid(c, t, l->lay));
    Buf *b = fb(c);
    uint32_t id = nid(c);
    w(b, (uint32_t)(4 + l->ni + (extra ? 1 : 0)) << 16 | OpAccessChain);
    w(b, p);
    w(b, id);
    w(b, l->base);
    for (int i = 0; i < l->ni; i++) w(b, l->idx[i]);
    if (extra) w(b, extra);
    return id;
}
static Val load(Ctx *c, LV *l) {
    if (l->t.arr || l->t.b == B_STRUCT) die(c, 0, "arrays and blocks cannot be used as values");
    uint32_t p = chain(c, l, l->t, 0);
    Val v = emitv(c, OpLoad, l->t, l->prec, 1, &p);
    if (l->nswz) v = shuffle(c, v, l->swz, l->nswz);
    return v;
}
static Type lvtype(const LV *l) {
    Type t = l->t;
    if (l->nswz) t.n = (uint8_t)l->nswz;
    return t;
}
static void store(Ctx *c, LV *l, Val v) {
    if (l->ro) die(c, 0, "assignment to a read-only value");
    v = settle(c, v, l->prec);
    if (!l->nswz) {
        uint32_t p = chain(c, l, l->t, 0);
        ins(fb(c), OpStore, 2, p, v.id);
        return;
    }
    for (int i = 0; i < l->nswz; i++)
        for (int j = 0; j < i; j++)
            if (l->swz[i] == l->swz[j]) die(c, 0, "repeated component in an assignment");
    if (l->nswz == 1) {
        uint32_t p = chain(c, l, ty(l->t.b, 1), kint(c, l->swz[0]));
        ins(fb(c), OpStore, 2, p, v.id);
        return;
    }
    uint32_t p = chain(c, l, l->t, 0);
    Val cur = emitv(c, OpLoad, l->t, l->prec, 1, &p);
    uint32_t a[6] = {cur.id, v.id, 0, 1, 2, 3};
    for (int j = 0; j < l->nswz; j++) a[2 + l->swz[j]] = (uint32_t)(l->t.n + j);
    Val r = emitv(c, OpVectorShuffle, l->t, l->prec, 2 + l->t.n, a);
    ins(fb(c), OpStore, 2, p, r.id);
}
/* a value converted for a variable of type t (implicit conversions only) */
static Val assign_conv(Ctx *c, Val v, Type t, int line) {
    if (teq(v.t, t)) return v;
    if (isvec(v.t) && isvec(t) && v.t.n == t.n && v.t.b != B_BOOL && t.b != B_BOOL &&
        (t.b == B_FLOAT || (t.b == B_UINT && v.t.b == B_INT)))
        return cvt(c, v, t.b);
    die(c, line, "type mismatch in assignment");
}

/* ---- operators ------------------------------------------------------------------------- */
static int arith_base(Ctx *c, Val a, Val b) {
    if (!isvec(a.t) || !isvec(b.t) || a.t.b == B_BOOL || b.t.b == B_BOOL) die(c, 0, "operator needs numbers");
    if (a.t.b == B_FLOAT || b.t.b == B_FLOAT) return B_FLOAT;
    if (a.t.b == B_UINT || b.t.b == B_UINT) return B_UINT;
    return B_INT;
}
static void same_size(Ctx *c, Val *a, Val *b) {
    if (a->t.n == b->t.n) return;
    if (a->t.n == 1) *a = splat(c, *a, b->t.n);
    else if (b->t.n == 1) *b = splat(c, *b, a->t.n);
    else die(c, 0, "vector size mismatch");
}
static Val binop(Ctx *c, int op, Val a, Val b) {
    uint32_t ab[2];
    switch (op) {
        case '+': case '-': case '*': case '/': case '%': {
            if (a.t.m || b.t.m) {
                if (op != '*') die(c, 0, "unsupported matrix operator");
                a = cvt(c, a, B_FLOAT);
                b = cvt(c, b, B_FLOAT);
                if (a.t.m && b.t.m) {
                    Type t = a.t;
                    t.m = b.t.m;
                    return op2(c, OpMatrixTimesMatrix, t, a, b);
                }
                if (a.t.m && b.t.n > 1) return op2(c, OpMatrixTimesVector, ty(B_FLOAT, a.t.n), a, b);
                if (b.t.m && a.t.n > 1) return op2(c, OpVectorTimesMatrix, ty(B_FLOAT, b.t.m), a, b);
                return a.t.m ? op2(c, OpMatrixTimesScalar, a.t, a, b) : op2(c, OpMatrixTimesScalar, b.t, b, a);
            }
            int bs = arith_base(c, a, b);
            if (op == '%' && bs == B_FLOAT) die(c, 0, "%% needs integers");
            a = cvt(c, a, bs);
            b = cvt(c, b, bs);
            if (a.isk && b.isk && op != '%') { /* folded as glslang does */
                same_size(c, &a, &b);
                uint32_t k[4];
                for (int i = 0; i < a.t.n; i++) {
                    uint32_t x = a.k[i], y = b.k[i];
                    if (bs == B_FLOAT) {
                        float fx = bitsf(x), fy = bitsf(y);
                        k[i] = fbits(op == '+' ? fx + fy : op == '-' ? fx - fy : op == '*' ? fx * fy : fx / fy);
                    } else if (op == '/') {
                        if (!y || (bs == B_INT && x == 0x80000000u && y == 0xffffffffu)) goto no_fold;
                        k[i] = bs == B_INT ? (uint32_t)((int32_t)x / (int32_t)y) : x / y;
                    } else
                        k[i] = op == '+' ? x + y : op == '-' ? x - y : x * y;
                }
                return kv(c, a.t, k);
            }
        no_fold:
            if (op == '*' && bs == B_FLOAT && a.t.n != b.t.n && (a.t.n == 1 || b.t.n == 1)) {
                Val v = a.t.n == 1 ? b : a, s = a.t.n == 1 ? a : b;
                return op2(c, OpVectorTimesScalar, v.t, v, s);
            }
            same_size(c, &a, &b);
            int f = bs == B_FLOAT, u = bs == B_UINT, opc;
            switch (op) {
                case '+': opc = f ? OpFAdd : OpIAdd; break;
                case '-': opc = f ? OpFSub : OpISub; break;
                case '*': opc = f ? OpFMul : OpIMul; break;
                case '/': opc = f ? OpFDiv : u ? OpUDiv : OpSDiv; break;
                default: opc = u ? OpUMod : OpSMod; break;
            }
            return op2(c, opc, a.t, a, b);
        }
        case '&': case '|': case '^': {
            int bs = arith_base(c, a, b);
            if (bs == B_FLOAT) die(c, 0, "bitwise operator needs integers");
            a = cvt(c, a, bs);
            b = cvt(c, b, bs);
            same_size(c, &a, &b);
            return op2(c, op == '&' ? OpBitwiseAnd : op == '|' ? OpBitwiseOr : OpBitwiseXor, a.t, a, b);
        }
        case P_SHL: case P_SHR: {
            if (arith_base(c, a, b) == B_FLOAT || a.t.b == B_FLOAT || b.t.b == B_FLOAT)
                die(c, 0, "shift needs integers");
            if (a.t.n != b.t.n) {
                if (b.t.n != 1) die(c, 0, "vector size mismatch");
                b = splat(c, b, a.t.n);
            }
            int opc = op == P_SHL ? OpShiftLeftLogical : a.t.b == B_INT ? OpShiftRightArithmetic : OpShiftRightLogical;
            return op2(c, opc, a.t, a, b);
        }
        case '<': case '>': case P_LE: case P_GE: {
            int bs = arith_base(c, a, b);
            if (a.t.n != 1 || b.t.n != 1) die(c, 0, "comparison needs scalars");
            a = cvt(c, a, bs);
            b = cvt(c, b, bs);
            static const int tab[3][4] = {{OpFOrdLessThan, OpFOrdGreaterThan, OpFOrdLessThanEqual, OpFOrdGreaterThanEqual},
                                          {OpSLessThan, OpSGreaterThan, OpSLessThanEqual, OpSGreaterThanEqual},
                                          {OpULessThan, OpUGreaterThan, OpULessThanEqual, OpUGreaterThanEqual}};
            int k = op == '<' ? 0 : op == '>' ? 1 : op == P_LE ? 2 : 3;
            if (a.isk && b.isk) {
                uint32_t x = a.k[0], y = b.k[0], r;
                if (bs == B_FLOAT) {
                    float fx = bitsf(x), fy = bitsf(y);
                    r = k == 0 ? fx < fy : k == 1 ? fx > fy : k == 2 ? fx <= fy : fx >= fy;
                } else if (bs == B_INT) {
                    int32_t sx = (int32_t)x, sy = (int32_t)y;
                    r = k == 0 ? sx < sy : k == 1 ? sx > sy : k == 2 ? sx <= sy : sx >= sy;
                } else
                    r = k == 0 ? x < y : k == 1 ? x > y : k == 2 ? x <= y : x >= y;
                return ksplat(c, ty(B_BOOL, 1), r);
            }
            return opb(c, tab[bs == B_FLOAT ? 0 : bs == B_INT ? 1 : 2][k], ty(B_BOOL, 1), a, b);
        }
        case P_EQ: case P_NE: {
            int opc;
            if (a.t.b == B_BOOL && b.t.b == B_BOOL && isvec(a.t) && isvec(b.t)) {
                opc = op == P_EQ ? OpLogicalEqual : OpLogicalNotEqual;
            } else {
                int bs = arith_base(c, a, b);
                a = cvt(c, a, bs);
                b = cvt(c, b, bs);
                opc = bs == B_FLOAT ? (op == P_EQ ? OpFOrdEqual : OpFUnordNotEqual) : (op == P_EQ ? OpIEqual : OpINotEqual);
            }
            if (a.t.n != b.t.n) die(c, 0, "vector size mismatch");
            if (a.isk && b.isk) {
                bool eq = true;
                for (int i = 0; i < a.t.n; i++)
                    eq &= a.t.b == B_FLOAT ? bitsf(a.k[i]) == bitsf(b.k[i]) : a.k[i] == b.k[i];
                return ksplat(c, ty(B_BOOL, 1), op == P_EQ ? eq : !eq);
            }
            Val r = opb(c, opc, ty(B_BOOL, a.t.n), a, b);
            if (a.t.n > 1) r = emitv(c, op == P_EQ ? OpAll : OpAny, ty(B_BOOL, 1), 0, 1, &r.id);
            return r;
        }
        case P_LAND: case P_LOR: case P_LXOR:
            if (!teq(a.t, ty(B_BOOL, 1)) || !teq(b.t, ty(B_BOOL, 1))) die(c, 0, "logical operator needs booleans");
            ab[0] = a.id;
            ab[1] = b.id;
            return emitv(c, op == P_LAND ? OpLogicalAnd : op == P_LOR ? OpLogicalOr : OpLogicalNotEqual, a.t, 0, 2, ab);
        default: die(c, 0, "unsupported operator");
    }
}
static int compound_op(int p) {
    switch (p) {
        case P_ADDA: return '+';
        case P_SUBA: return '-';
        case P_MULA: return '*';
        case P_DIVA: return '/';
        case P_MODA: return '%';
        case P_SHLA: return P_SHL;
        case P_SHRA: return P_SHR;
        case P_ANDA: return '&';
        case P_ORA: return '|';
        default: return '^';
    }
}

/* no assignment, increment or user function call (those may emit code or discard) */
static bool pure(Ctx *c, Node *n) {
    if (!n) return true;
    switch (n->k) {
        case N_ASSIGN: case N_POST: return false;
        case N_UN: if (n->op == P_INC || n->op == P_DEC) return false; break;
        case N_CALL: {
            Sym *y = lookup(c, n->s, n->len);
            if (y && y->kind == SK_FUNC) return false;
        } /* fall through */
        case N_CTOR:
            for (Node *x = n->a; x; x = x->next)
                if (!pure(c, x)) return false;
            return true;
        default: break;
    }
    return pure(c, n->a) && pure(c, n->b) && pure(c, n->c);
}
static Val cond_val(Ctx *c, Node *n) {
    Val v = ex(c, n);
    if (!teq(v.t, ty(B_BOOL, 1))) die(c, n->line, "condition must be a boolean");
    return v;
}
static void branch(Ctx *c, uint32_t to) {
    ins(fb(c), OpBranch, 1, to);
    c->term = true;
}

/* ---- built-in functions ---------------------------------------------------------------- */
enum { G_GEN, G_SCALAR };
static const struct {
    const char *s;
    uint8_t na, kind, f, si, ui;
} std450[] = {
    {"abs", 1, G_GEN, 4, 5, 0},         {"sign", 1, G_GEN, 6, 7, 0},       {"floor", 1, G_GEN, 8, 0, 0},
    {"ceil", 1, G_GEN, 9, 0, 0},        {"fract", 1, G_GEN, 10, 0, 0},     {"trunc", 1, G_GEN, 3, 0, 0},
    {"round", 1, G_GEN, 1, 0, 0},       {"roundEven", 1, G_GEN, 2, 0, 0},  {"radians", 1, G_GEN, 11, 0, 0},
    {"degrees", 1, G_GEN, 12, 0, 0},    {"sin", 1, G_GEN, 13, 0, 0},       {"cos", 1, G_GEN, 14, 0, 0},
    {"tan", 1, G_GEN, 15, 0, 0},        {"asin", 1, G_GEN, 16, 0, 0},      {"acos", 1, G_GEN, 17, 0, 0},
    {"atan", 1, G_GEN, 18, 0, 0},       {"atan", 2, G_GEN, 25, 0, 0},      {"pow", 2, G_GEN, 26, 0, 0},
    {"exp", 1, G_GEN, 27, 0, 0},        {"log", 1, G_GEN, 28, 0, 0},       {"exp2", 1, G_GEN, 29, 0, 0},
    {"log2", 1, G_GEN, 30, 0, 0},       {"sqrt", 1, G_GEN, 31, 0, 0},      {"inversesqrt", 1, G_GEN, 32, 0, 0},
    {"min", 2, G_GEN, 37, 39, 38},      {"max", 2, G_GEN, 40, 42, 41},     {"clamp", 3, G_GEN, 43, 45, 44},
    {"mix", 3, G_GEN, 46, 0, 0},        {"step", 2, G_GEN, 48, 0, 0},      {"smoothstep", 3, G_GEN, 49, 0, 0},
    {"fma", 3, G_GEN, 50, 0, 0},        {"normalize", 1, G_GEN, 69, 0, 0}, {"reflect", 2, G_GEN, 71, 0, 0},
    {"cross", 2, G_GEN, 68, 0, 0},      {"length", 1, G_SCALAR, 66, 0, 0}, {"distance", 2, G_SCALAR, 67, 0, 0},
};
static bool name_is(Node *n, const char *s) { return n->len == (int)strlen(s) && !memcmp(n->s, s, (size_t)n->len); }

static Val texture_call(Ctx *c, Node *n, Val *a, int na) {
    if (na < 2 || a[0].t.b != B_SAMP || a[0].t.arr) die(c, n->line, "%.*s needs a sampler", n->len, n->s);
    int sd = a[0].t.sd;
    bool shadow = sd == SD_2DSHADOW, proj = name_is(n, "textureProj"), lod = name_is(n, "textureLod"),
         grad = name_is(n, "textureGrad");
    Val p = settle(c, cvt(c, a[1], B_FLOAT), 0);
    /* coordinate sizes: 2D 2, cube / 3D / 2DShadow (+ the reference depth) 3; projective: one more (q), and 2D
     * also takes a vec4 (s, t, unused, q) */
    if (proj && sd == SD_CUBE) die(c, n->line, "textureProj of a cube");
    int want = (sd == SD_2D ? 2 : 3) + (proj ? 1 : 0);
    if (!isvec(p.t) || (p.t.n != want && !(proj && sd == SD_2D && p.t.n == 4)))
        die(c, n->line, "bad coordinate for %.*s", n->len, n->s);
    uint32_t ops[8];
    int k = 0;
    ops[k++] = a[0].id;
    Val dref = {0};
    if (proj && (p.t.n == 4 && (sd == SD_2D || shadow))) { /* (s, t, r, q): q goes right after the coordinate */
        if (shadow) dref = extract(c, p, 2);
        static const uint8_t s3[] = {0, 1, 3};
        p = shuffle(c, p, s3, 3);
    } else if (shadow)
        dref = extract(c, p, 2);
    ops[k++] = p.id;
    if (shadow) ops[k++] = dref.id;
    bool explicit_lod = lod || grad || !c->frag;
    int nfixed = na;
    if (lod) {
        if (na != 3) die(c, n->line, "textureLod takes 3 arguments");
        Val l = settle(c, cvt(c, a[2], B_FLOAT), 0);
        ops[k++] = 2; /* Lod */
        ops[k++] = l.id;
    } else if (grad) {
        if (na != 4) die(c, n->line, "textureGrad takes 4 arguments");
        Val dx = settle(c, cvt(c, a[2], B_FLOAT), 0), dy = settle(c, cvt(c, a[3], B_FLOAT), 0);
        ops[k++] = 4; /* Grad */
        ops[k++] = dx.id;
        ops[k++] = dy.id;
    } else if (na == 3) {
        if (!c->frag) die(c, n->line, "bias outside a fragment shader");
        Val bias = settle(c, cvt(c, a[2], B_FLOAT), 0);
        ops[k++] = 1; /* Bias */
        ops[k++] = bias.id;
    } else if (na != 2)
        die(c, n->line, "too many arguments to %.*s", n->len, n->s);
    else if (!c->frag) { /* no implicit level of detail outside fragment shaders: level 0 */
        ops[k++] = 2;
        ops[k++] = kscal(c, B_FLOAT, 0);
    }
    (void)nfixed;
    int opc = proj ? (shadow ? (explicit_lod ? OpImageSampleProjDrefExplicitLod : OpImageSampleProjDrefImplicitLod)
                             : (explicit_lod ? OpImageSampleProjExplicitLod : OpImageSampleProjImplicitLod))
                   : (shadow ? (explicit_lod ? OpImageSampleDrefExplicitLod : OpImageSampleDrefImplicitLod)
                             : (explicit_lod ? OpImageSampleExplicitLod : OpImageSampleImplicitLod));
    return emitv(c, opc, ty(B_FLOAT, shadow ? 1 : 4), a[0].prec, k, ops);
}

static Val builtin(Ctx *c, Node *n, Val *a, int na) {
    if (name_is(n, "texture") || name_is(n, "textureProj") || name_is(n, "textureLod") || name_is(n, "textureGrad"))
        return texture_call(c, n, a, na);
    for (int i = 0; i < na; i++)
        if (!isvec(a[i].t)) die(c, n->line, "bad argument %d to %.*s", i + 1, n->len, n->s);
    if (name_is(n, "mix") && na == 3 && a[2].t.b == B_BOOL) { /* a component-wise select */
        int bs = arith_base(c, a[0], a[1]);
        Val v[2] = {cvt(c, a[0], bs), cvt(c, a[1], bs)}, s = a[2];
        same_size(c, &v[0], &v[1]);
        if (s.t.n != v[0].t.n) {
            if (s.t.n != 1) die(c, n->line, "mix: selector size");
            s = splat(c, s, v[0].t.n);
        }
        Val sv[2] = {v[1], v[0]};
        return opn(c, OpSelect, v[0].t, sv, 2, &s.id, 1);
    }
    if (name_is(n, "dot")) {
        if (na != 2) die(c, n->line, "dot takes 2 arguments");
        Val x = cvt(c, a[0], B_FLOAT), y = cvt(c, a[1], B_FLOAT);
        if (x.t.n != y.t.n) die(c, n->line, "dot: vector sizes differ");
        return op2(c, x.t.n == 1 ? OpFMul : OpDot, ty(B_FLOAT, 1), x, y);
    }
    if (name_is(n, "any") || name_is(n, "all") || name_is(n, "not")) {
        if (na != 1 || a[0].t.b != B_BOOL || a[0].t.n < 2) die(c, n->line, "%.*s needs a bvec", n->len, n->s);
        if (name_is(n, "not")) return emitv(c, OpLogicalNot, a[0].t, 0, 1, &a[0].id);
        return emitv(c, name_is(n, "any") ? OpAny : OpAll, ty(B_BOOL, 1), 0, 1, &a[0].id);
    }
    static const char *const cmps[] = {"lessThan", "greaterThan", "lessThanEqual", "greaterThanEqual", "equal",
                                       "notEqual"};
    for (int k = 0; k < 6; k++) {
        if (!name_is(n, cmps[k])) continue;
        if (na != 2 || a[0].t.n != a[1].t.n || a[0].t.n < 2) die(c, n->line, "%s needs two vectors", cmps[k]);
        int bs = arith_base(c, a[0], a[1]);
        Val v[2] = {cvt(c, a[0], bs), cvt(c, a[1], bs)};
        static const int tab[3][6] = {
            {OpFOrdLessThan, OpFOrdGreaterThan, OpFOrdLessThanEqual, OpFOrdGreaterThanEqual, OpFOrdEqual,
             OpFUnordNotEqual},
            {OpSLessThan, OpSGreaterThan, OpSLessThanEqual, OpSGreaterThanEqual, OpIEqual, OpINotEqual},
            {OpULessThan, OpUGreaterThan, OpULessThanEqual, OpUGreaterThanEqual, OpIEqual, OpINotEqual}};
        bool und;
        int pend;
        uint8_t p = opprec(c, v, 2, &und, &pend);
        if (und) v[0] = settle(c, v[0], 0), v[1] = settle(c, v[1], 0);
        uint32_t ops[2] = {v[0].id, v[1].id};
        Val r = emitv(c, tab[bs == B_FLOAT ? 0 : bs == B_INT ? 1 : 2][k], ty(B_BOOL, v[0].t.n), 0, 2, ops);
        if (p == 1) relax_id(c, r.id); /* glslang marks these function results, unlike the operators' */
        return r;
    }
    if (name_is(n, "dFdx") || name_is(n, "dFdy") || name_is(n, "fwidth")) {
        if (!c->frag) die(c, n->line, "derivatives outside a fragment shader");
        if (na != 1) die(c, n->line, "%.*s takes 1 argument", n->len, n->s);
        Val x = cvt(c, a[0], B_FLOAT);
        return op1(c, name_is(n, "dFdx") ? OpDPdx : name_is(n, "dFdy") ? OpDPdy : OpFwidth, x.t, x);
    }
    if (name_is(n, "mod")) {
        if (na != 2) die(c, n->line, "mod takes 2 arguments");
        Val x = cvt(c, a[0], B_FLOAT), y = cvt(c, a[1], B_FLOAT);
        same_size(c, &x, &y);
        return op2(c, OpFMod, x.t, x, y);
    }
    for (size_t i = 0; i < sizeof std450 / sizeof *std450; i++) {
        if (!name_is(n, std450[i].s) || std450[i].na != na) continue;
        int nn = 1;
        bool allint = true, alluint = true;
        for (int j = 0; j < na; j++) {
            if (a[j].t.b == B_BOOL) die(c, n->line, "%s needs numbers", std450[i].s);
            if (a[j].t.n > nn) nn = a[j].t.n;
            allint &= a[j].t.b == B_INT;
            alluint &= a[j].t.b == B_UINT;
        }
        int bs = B_FLOAT, op = std450[i].f;
        if (allint && std450[i].si) bs = B_INT, op = std450[i].si;
        else if (alluint && std450[i].ui) bs = B_UINT, op = std450[i].ui;
        Val v[4];
        for (int j = 0; j < na; j++) v[j] = splat(c, cvt(c, a[j], bs), nn);
        if (op == 4 && v[0].isk) { /* FAbs of a constant: folded as glslang does */
            uint32_t k[4];
            for (int j = 0; j < v[0].t.n; j++) k[j] = v[0].k[j] & 0x7fffffffu;
            return kv(c, v[0].t, k);
        }
        uint32_t pre[2] = {c->ext, (uint32_t)op};
        return opn(c, OpExtInst, std450[i].kind == G_SCALAR ? ty(B_FLOAT, 1) : ty(bs, nn), v, na, pre, 2);
    }
    die(c, n->line, "unknown function %.*s", n->len, n->s);
}

static Val ctor(Ctx *c, Node *n, Val *a, int na) {
    Type t = n->t;
    if (t.b == B_VOID || t.b == B_SAMP || !na) die(c, n->line, "bad constructor");
    for (int i = 0; i < na; i++)
        if (!isvec(a[i].t) && !a[i].t.m) die(c, n->line, "bad constructor argument");
    if (t.m) { /* matrices: a diagonal, or columns from all the components in order */
        uint8_t pr = 0;
        for (int i = 0; i < na; i++) {
            a[i] = settle(c, a[i], 0);
            if (!a[i].isk && a[i].prec > pr) pr = a[i].prec;
        }
        Type col = ty(B_FLOAT, t.n);
        uint32_t comps[16], cols[4];
        int k = 0;
        if (na == 1 && a[0].t.m) {
            if (teq(a[0].t, t)) return a[0];
            die(c, n->line, "matrix resizing is not supported");
        }
        if (na == 1 && a[0].t.n == 1) {
            Val s = cvt(c, a[0], B_FLOAT);
            uint32_t z = kscal(c, B_FLOAT, 0);
            for (int j = 0; j < t.m; j++)
                for (int i = 0; i < t.n; i++) comps[k++] = i == j ? s.id : z;
        } else {
            for (int i = 0; i < na; i++) {
                if (a[i].t.m) die(c, n->line, "bad matrix constructor");
                Val v = cvt(c, a[i], B_FLOAT);
                for (int j = 0; j < v.t.n; j++) {
                    if (k == 16) die(c, n->line, "too many components");
                    comps[k++] = extract(c, v, j).id;
                }
            }
            if (k != t.n * t.m) die(c, n->line, "wrong number of matrix components");
        }
        for (int j = 0; j < t.m; j++) cols[j] = emitv(c, OpCompositeConstruct, col, 0, t.n, comps + j * t.n).id;
        Val r = emitv(c, OpCompositeConstruct, t, 0, t.m, cols);
        r.prec = pr;
        return r;
    }
    if (a[0].t.m) die(c, n->line, "vector from a matrix is not supported");
    if (t.n == 1) {
        if (na != 1) die(c, n->line, "too many arguments");
        Val v = cvt(c, extract(c, a[0], 0), t.b);
        return unprec(c, v, a[0].t.b == B_BOOL ? v.id : 0);
    }
    /* one argument: no precision of its own (see unprec) */
    if (na == 1) {
        Val v = cvt(c, a[0], t.b);
        v = unprec(c, v, a[0].t.b == B_BOOL ? v.id : 0);
        if (v.t.n == 1) return splat(c, v, t.n);
        if (v.t.n < t.n) die(c, n->line, "too few constructor arguments");
        static const uint8_t first[] = {0, 1, 2, 3};
        return shuffle(c, v, first, t.n);
    }
    Val vs[4];
    uint32_t kk[4];
    int tot = 0, nids = 0;
    bool allk = true;
    for (int i = 0; i < na; i++) {
        Val v = cvt(c, a[i], t.b);
        int need = t.n - tot;
        if (need <= 0) die(c, n->line, "too many constructor arguments");
        if (v.t.n > need) {
            if (i != na - 1) die(c, n->line, "too many constructor arguments");
            static const uint8_t first[] = {0, 1, 2, 3};
            v = shuffle(c, v, first, need);
        }
        if (v.isk) memcpy(kk + tot, v.k, (size_t)v.t.n * 4);
        else allk = false;
        vs[nids++] = v;
        tot += v.t.n;
    }
    if (tot != t.n) die(c, n->line, "too few constructor arguments");
    if (allk) return kv(c, t, kk);
    return opn(c, OpCompositeConstruct, t, vs, nids, NULL, 0);
}

/* ---- user functions: inlined ----------------------------------------------------------- */
static void stmt(Ctx *c, Node *n);
static int conv_cost(Type from, Type to) {
    if (teq(from, to)) return 0;
    if (!isvec(from) || !isvec(to) || from.n != to.n) return -1;
    if (to.b == B_FLOAT && (from.b == B_INT || from.b == B_UINT)) return 1;
    if (to.b == B_UINT && from.b == B_INT) return 1;
    return -1;
}
static Val call(Ctx *c, Node *n) {
    Val a[16];
    LV lv[16];
    bool islv[16];
    int na = 0;
    Sym *y = lookup(c, n->s, n->len);
    bool user = y && y->kind == SK_FUNC;
    for (Node *x = n->a; x; x = x->next) {
        if (na == 16) die(c, n->line, "too many arguments");
        islv[na] = user && lval(c, x, &lv[na]);
        if (islv[na] && lv[na].t.b == B_SAMP) {
            memset(&a[na], 0, sizeof a[na]);
            a[na].t = lv[na].t;
        } else if (islv[na])
            a[na] = load(c, &lv[na]);
        else
            a[na] = ex(c, x);
        na++;
    }
    if (!user) return builtin(c, n, a, na);
    Func *best = NULL;
    int bestcost = 1 << 30;
    for (Func *f = y->fn; f; f = f->next) {
        if (f->np != na) continue;
        int cost = 0;
        for (int i = 0; i < na && cost >= 0; i++) {
            int k = conv_cost(a[i].t, f->p[i].t);
            if (k < 0 || (k && f->p[i].q)) cost = -1;
            else cost += k;
        }
        if (cost >= 0 && cost < bestcost) {
            best = f;
            bestcost = cost;
        }
    }
    if (!best) die(c, n->line, "no matching overload of %.*s", n->len, n->s);
    if (c->inl_depth >= 8) die(c, n->line, "functions nested too deep");
    int lo = c->inl_lo, hi = c->inl_hi, mark = c->nsym;
    uint32_t pv[16];
    /* the parameters: copies, except samplers, which name the caller's */
    for (int i = 0; i < na; i++) {
        Param *p = &best->p[i];
        if (p->t.b == B_SAMP) {
            if (!islv[i] || lv[i].ni) die(c, n->line, "sampler argument must be a sampler variable");
            pv[i] = lv[i].base;
        } else {
            if (p->q && (!islv[i] || lv[i].ro)) die(c, n->line, "out argument must be writable");
            pv[i] = fvar(c, p->t, p->prec);
            if (p->q != 1) ins(fb(c), OpStore, 2, pv[i], settle(c, assign_conv(c, a[i], p->t, n->line), p->prec).id);
        }
    }
    c->inl_lo = c->nglob;
    c->inl_hi = c->nsym;
    for (int i = 0; i < na; i++) {
        Param *p = &best->p[i];
        Sym *s = addsym(c, p->s, p->len);
        s->kind = SK_VAR;
        s->ptr = pv[i];
        s->t = p->t;
        s->prec = p->prec;
        s->sc = p->t.b == B_SAMP ? lv[i].sc : SC_FUNCTION;
        s->ro = p->t.b == B_SAMP;
    }
    c->inl_depth++;
    Node *last = best->body->a;
    while (last && last->next) last = last->next;
    for (Node *s = best->body->a; s; s = s->next) {
        if (s == last && s->k == S_RET) break;
        stmt(c, s);
    }
    Val r;
    memset(&r, 0, sizeof r);
    r.t = best->ret;
    if (last && last->k == S_RET && last->a) {
        r = settle(c, assign_conv(c, ex(c, last->a), best->ret, last->line), best->rprec);
        if (!r.isk) r.prec = best->rprec;
    } else if (best->ret.b != B_VOID)
        die(c, n->line, "%.*s: no final return", n->len, n->s);
    c->inl_depth--;
    for (int i = 0; i < na; i++)
        if (best->p[i].q) {
            Val v = emitv(c, OpLoad, best->p[i].t, best->p[i].prec, 1, &pv[i]);
            store(c, &lv[i], assign_conv(c, v, lvtype(&lv[i]), n->line));
        }
    c->nsym = mark;
    c->inl_lo = lo;
    c->inl_hi = hi;
    return r;
}

/* ---- expressions (code) ---------------------------------------------------------------- */
static Val ex(Ctx *c, Node *n) {
    c->line = n->line;
    uint32_t ops[4];
    switch (n->k) {
        case N_LIT: return kv(c, n->t, &n->v);
        case N_ID: case N_FIELD: case N_INDEX: {
            LV l;
            if (lval(c, n, &l)) return load(c, &l);
            Val b = ex(c, n->a);
            if (!isvec(b.t)) die(c, n->line, "bad use of a value");
            if (n->k == N_FIELD) {
                uint8_t s[4];
                int k = parse_swz(n->s, n->len, s);
                if (!k) die(c, n->line, "bad swizzle .%.*s", n->len, n->s);
                for (int i = 0; i < k; i++)
                    if (s[i] >= b.t.n && b.t.n > 1) die(c, n->line, "swizzle .%.*s out of range", n->len, n->s);
                return shuffle(c, b, s, k);
            }
            Val i = ex(c, n->b);
            if (b.t.n == 1 || (i.t.b != B_INT && i.t.b != B_UINT)) die(c, n->line, "bad index");
            if (i.isk) {
                if (i.k[0] >= b.t.n) die(c, n->line, "index out of range");
                return extract(c, b, (int)i.k[0]);
            }
            ops[0] = b.id;
            ops[1] = i.id;
            return fin(c, emitv(c, OpVectorExtractDynamic, ty(b.t.b, 1), b.und ? 0 : b.prec, 2, ops), b.und, b.pend);
        }
        case N_CALL: return call(c, n);
        case N_CTOR: {
            Val a[16];
            int na = 0;
            for (Node *x = n->a; x; x = x->next) {
                if (na == 16) die(c, n->line, "too many arguments");
                a[na++] = ex(c, x);
            }
            return ctor(c, n, a, na);
        }
        case N_UN: {
            if (n->op == P_INC || n->op == P_DEC) {
                LV l;
                if (!lval(c, n->a, &l)) die(c, n->line, "++/-- needs a variable");
                Val v = load(c, &l);
                Val one = ksplat(c, v.t, v.t.b == B_FLOAT ? 0x3f800000u : 1);
                Val r = binop(c, n->op == P_INC ? '+' : '-', v, one);
                store(c, &l, r);
                return r;
            }
            Val v = ex(c, n->a);
            if (n->op == '+') return v;
            if (n->op == '!') {
                if (!teq(v.t, ty(B_BOOL, 1))) die(c, n->line, "! needs a boolean");
                if (v.isk) return ksplat(c, v.t, !v.k[0]);
                return emitv(c, OpLogicalNot, v.t, 0, 1, &v.id);
            }
            if (!isvec(v.t) || v.t.b == B_BOOL) die(c, n->line, "bad operand");
            if (n->op == '~') {
                if (v.t.b == B_FLOAT) die(c, n->line, "~ needs an integer");
                return op1(c, OpNot, v.t, v);
            }
            if (v.isk) {
                uint32_t k[4];
                for (int i = 0; i < v.t.n; i++) k[i] = v.t.b == B_FLOAT ? v.k[i] ^ 0x80000000u : 0u - v.k[i];
                return kv(c, v.t, k);
            }
            return op1(c, v.t.b == B_FLOAT ? OpFNegate : OpSNegate, v.t, v);
        }
        case N_POST: {
            LV l;
            if (!lval(c, n->a, &l)) die(c, n->line, "++/-- needs a variable");
            Val v = load(c, &l);
            Val one = ksplat(c, v.t, v.t.b == B_FLOAT ? 0x3f800000u : 1);
            store(c, &l, binop(c, n->op == P_INC ? '+' : '-', v, one));
            return v;
        }
        case N_BIN: {
            if (n->op == P_LAND || n->op == P_LOR) {
                Val l = cond_val(c, n->a);
                if (pure(c, n->b)) {
                    Val r = cond_val(c, n->b);
                    return binop(c, n->op, l, r);
                }
                fb(c);
                uint32_t from = c->cur, lr = nid(c), lm = nid(c);
                ins(fb(c), OpSelectionMerge, 2, lm, 0u);
                ins(fb(c), OpBranchConditional, 3, l.id, n->op == P_LAND ? lr : lm, n->op == P_LAND ? lm : lr);
                c->term = true;
                label(c, lr);
                Val r = cond_val(c, n->b);
                fb(c);
                uint32_t rend = c->cur;
                branch(c, lm);
                label(c, lm);
                uint32_t ph[4] = {l.id, from, r.id, rend};
                return emitv(c, OpPhi, ty(B_BOOL, 1), 0, 4, ph);
            }
            Val a = ex(c, n->a);
            Val b = ex(c, n->b);
            return binop(c, n->op, a, b);
        }
        case N_ASSIGN: {
            LV l;
            if (!lval(c, n->a, &l)) die(c, n->line, "assignment to something that is not a variable");
            Val r = ex(c, n->b);
            if (n->op != '=') {
                Val cur = load(c, &l);
                r = binop(c, compound_op(n->op), cur, r);
            }
            r = assign_conv(c, r, lvtype(&l), n->line);
            store(c, &l, r);
            return r;
        }
        case N_COND: {
            Val cv = cond_val(c, n->a);
            if (pure(c, n->b) && pure(c, n->c)) {
                Val x = ex(c, n->b);
                Val y = ex(c, n->c);
                if (!teq(x.t, y.t)) {
                    int bs = arith_base(c, x, y);
                    x = cvt(c, x, bs);
                    y = cvt(c, y, bs);
                    if (!teq(x.t, y.t)) die(c, n->line, "?: operands differ in type");
                }
                if (!isvec(x.t)) die(c, n->line, "?: needs scalars or vectors");
                if (cv.isk) return cv.k[0] ? x : y;
                Val s = splat(c, cv, x.t.n);
                Val sv[2] = {x, y};
                return opn(c, OpSelect, x.t, sv, 2, &s.id, 1);
            }
            uint32_t lt = nid(c), lf = nid(c), lm = nid(c);
            ins(fb(c), OpSelectionMerge, 2, lm, 0u);
            ins(fb(c), OpBranchConditional, 3, cv.id, lt, lf);
            c->term = true;
            label(c, lt);
            Val x = settle(c, ex(c, n->b), 0);
            uint32_t var = fvar(c, x.t, x.prec);
            ins(fb(c), OpStore, 2, var, x.id);
            branch(c, lm);
            label(c, lf);
            Val y = settle(c, assign_conv(c, ex(c, n->c), x.t, n->line), x.prec);
            ins(fb(c), OpStore, 2, var, y.id);
            branch(c, lm);
            label(c, lm);
            return emitv(c, OpLoad, x.t, x.prec, 1, &var);
        }
        case N_COMMA:
            ex(c, n->a);
            return ex(c, n->b);
        default: die(c, n->line, "not an expression");
    }
}

/* ---- statements (code) ----------------------------------------------------------------- */
static void loop_body(Ctx *c, Node *body, uint32_t brk, uint32_t cont) {
    if (c->nloop == 16) die(c, body->line, "loops nested too deep");
    c->loops[c->nloop].brk = brk;
    c->loops[c->nloop++].cont = cont;
    stmt(c, body);
    c->nloop--;
}
static void stmt(Ctx *c, Node *n) {
    c->line = n->line;
    switch (n->k) {
        case S_EMPTY: break;
        case S_EXPR: ex(c, n->a); break;
        case S_DECL:
            for (Node *d = n->a; d; d = d->next) {
                Val init = {0};
                if (d->b) {
                    if (d->t.arr) die(c, d->line, "array initializers are not supported");
                    init = settle(c, assign_conv(c, ex(c, d->b), d->t, d->line), d->prec);
                }
                uint32_t v = fvar(c, d->t, d->prec);
                if (d->b) ins(fb(c), OpStore, 2, v, init.id);
                Sym *s = addsym(c, d->s, d->len);
                s->kind = SK_VAR;
                s->ptr = v;
                s->sc = SC_FUNCTION;
                s->t = d->t;
                s->prec = d->prec;
            }
            break;
        case S_BLOCK: {
            int mark = c->nsym;
            for (Node *s = n->a; s; s = s->next) stmt(c, s);
            c->nsym = mark;
            break;
        }
        case S_IF: {
            Val cv = cond_val(c, n->a);
            uint32_t lt = nid(c), lm = nid(c), lf = n->c ? nid(c) : lm;
            ins(fb(c), OpSelectionMerge, 2, lm, 0u);
            ins(fb(c), OpBranchConditional, 3, cv.id, lt, lf);
            c->term = true;
            label(c, lt);
            int mark = c->nsym;
            stmt(c, n->b);
            c->nsym = mark;
            if (!c->term) branch(c, lm);
            if (n->c) {
                label(c, lf);
                stmt(c, n->c);
                c->nsym = mark;
                if (!c->term) branch(c, lm);
            }
            label(c, lm);
            break;
        }
        case S_FOR: case S_WHILE: case S_DO: {
            int mark = c->nsym;
            if (n->a) stmt(c, n->a);
            uint32_t lh = nid(c), lcond = nid(c), lb = nid(c), lcont = nid(c), lm = nid(c);
            branch(c, lh);
            label(c, lh);
            ins(fb(c), OpLoopMerge, 3, lm, lcont, 0u);
            if (n->k == S_DO) {
                branch(c, lb);
                label(c, lb);
                loop_body(c, n->d, lm, lcont);
                if (!c->term) branch(c, lcont);
                label(c, lcont);
                Val cv = cond_val(c, n->b);
                ins(fb(c), OpBranchConditional, 3, cv.id, lh, lm);
                c->term = true;
                (void)lcond;
            } else {
                branch(c, lcond);
                label(c, lcond);
                if (n->b) {
                    Val cv = cond_val(c, n->b);
                    ins(fb(c), OpBranchConditional, 3, cv.id, lb, lm);
                    c->term = true;
                } else
                    branch(c, lb);
                label(c, lb);
                loop_body(c, n->d, lm, lcont);
                if (!c->term) branch(c, lcont);
                label(c, lcont);
                if (n->c) ex(c, n->c);
                branch(c, lh);
            }
            label(c, lm);
            c->nsym = mark;
            break;
        }
        case S_BREAK: case S_CONT:
            if (!c->nloop) die(c, n->line, "break or continue outside a loop");
            branch(c, n->k == S_BREAK ? c->loops[c->nloop - 1].brk : c->loops[c->nloop - 1].cont);
            break;
        case S_RET:
            if (c->inl_depth) die(c, n->line, "return before the end of a function is not supported");
            if (n->a) die(c, n->line, "main returns no value");
            ins(fb(c), OpReturn, 0);
            c->term = true;
            break;
        case S_DISCARD:
            if (!c->frag) die(c, n->line, "discard outside a fragment shader");
            ins(fb(c), OpKill, 0);
            c->term = true;
            break;
        default: ex(c, n); break;
    }
}

/* ---- global declarations --------------------------------------------------------------- */
enum { Q_NONE, Q_IN, Q_OUT, Q_INOUT, Q_UNIFORM, Q_BUFFER, Q_CONST };
typedef struct {
    int storage, loc, set, binding, prec;
    bool std140, std430, pc, ro, flat;
} Quals;
static void quals(Ctx *c, Quals *q) {
    memset(q, 0, sizeof *q);
    q->loc = q->binding = -1;
    for (;;) {
        Tok *t = peek(c);
        if (tis(t, "layout")) {
            next(c);
            expect(c, '(');
            do {
                Tok *k = expect_id(c);
                int *dst = tis(k, "location") ? &q->loc : tis(k, "set") ? &q->set : tis(k, "binding") ? &q->binding : NULL;
                if (dst) {
                    expect(c, '=');
                    Tok *v = next(c);
                    if (v->k != T_INT && v->k != T_UINT) die(c, v->line, "layout value must be a number");
                    *dst = (int)v->v;
                } else if (tis(k, "std140")) q->std140 = true;
                else if (tis(k, "std430")) q->std430 = true;
                else if (tis(k, "push_constant")) q->pc = true;
                else die(c, k->line, "unsupported layout qualifier %.*s", k->len, k->s);
            } while (accept(c, ','));
            expect(c, ')');
        } else if (tis(t, "in")) next(c), q->storage = Q_IN;
        else if (tis(t, "out")) next(c), q->storage = Q_OUT;
        else if (tis(t, "inout")) next(c), q->storage = Q_INOUT;
        else if (tis(t, "uniform")) next(c), q->storage = Q_UNIFORM;
        else if (tis(t, "buffer")) next(c), q->storage = Q_BUFFER;
        else if (tis(t, "const")) next(c), q->storage = q->storage ? q->storage : Q_CONST;
        else if (tis(t, "readonly")) next(c), q->ro = true;
        else if (tis(t, "flat")) next(c), q->flat = true;
        else if (tis(t, "smooth")) next(c);
        else if (prec_kw(t)) q->prec = prec_kw(next(c));
        else return;
    }
}
static void global_block(Ctx *c, Quals *q, Tok *name) {
    if (c->nblk == 8) die(c, name->line, "too many blocks");
    int bi = c->nblk++;
    Blk *bk = &c->blk[bi];
    bk->lay = q->std430 ? 2 : q->std140 ? 1 : (q->storage == Q_BUFFER || q->pc) ? 2 : 1;
    expect(c, '{');
    while (!accept(c, '}')) {
        Quals mq;
        quals(c, &mq);
        Type t;
        Tok *tn = next(c);
        if (!type_name(tn, &t) || t.b == B_VOID || t.b == B_SAMP || t.b == B_BOOL)
            die(c, tn->line, "bad block member type '%.*s'", tn->len, tn->s);
        do {
            Tok *mn = expect_id(c);
            if (bk->nm == 32) die(c, mn->line, "too many block members");
            Member *m = &bk->m[bk->nm++];
            m->s = mn->s;
            m->len = mn->len;
            m->t = t;
            m->t.arr = array_suffix(c, q->storage == Q_BUFFER);
            m->prec = declprec(c, t, mq.prec);
            m->ro = q->storage != Q_BUFFER || q->ro || mq.ro;
            if (m->t.arr < 0 && !isp(peek(c), ';')) die(c, mn->line, "runtime array must come last");
        } while (accept(c, ','));
        expect(c, ';');
    }
    uint32_t mids[32], off = 0;
    for (int i = 0; i < bk->nm; i++) mids[i] = tid(c, bk->m[i].t, bk->lay);
    bk->tid = nid(c);
    w(&c->types, (uint32_t)(bk->nm + 2) << 16 | OpTypeStruct);
    w(&c->types, bk->tid);
    for (int i = 0; i < bk->nm; i++) w(&c->types, mids[i]);
    ins(&c->deco, OpDecorate, 2, bk->tid, D_BLOCK);
    for (int i = 0; i < bk->nm; i++) {
        Member *m = &bk->m[i];
        uint32_t size, align;
        lay_of(m->t, bk->lay, &size, &align);
        if (bk->lay == 1 && (m->t.arr || m->t.m)) align = (align + 15) & ~15u;
        off = (off + align - 1) / align * align;
        ins(&c->deco, OpMemberDecorate, 4, bk->tid, (uint32_t)i, D_OFFSET, off);
        if (m->t.m) {
            ins(&c->deco, OpMemberDecorate, 3, bk->tid, (uint32_t)i, D_COLMAJOR);
            ins(&c->deco, OpMemberDecorate, 4, bk->tid, (uint32_t)i, D_MATRIXSTRIDE, stride_of(m->t, bk->lay));
        }
        if (m->prec == 1 && m->t.b != B_BOOL) ins(&c->deco, OpMemberDecorate, 3, bk->tid, (uint32_t)i, D_RELAXED);
        if (q->storage == Q_BUFFER && m->ro) ins(&c->deco, OpMemberDecorate, 3, bk->tid, (uint32_t)i, D_NONWRITABLE);
        off += size;
    }
    uint32_t sc = q->pc ? SC_PUSHCONSTANT : q->storage == Q_BUFFER ? SC_STORAGEBUFFER : SC_UNIFORM;
    uint32_t var = nid(c);
    ins(&c->types, OpVariable, 3, ptid(c, sc, bk->tid), var, sc);
    if (!q->pc) {
        ins(&c->deco, OpDecorate, 3, var, D_SET, (uint32_t)q->set);
        ins(&c->deco, OpDecorate, 3, var, D_BINDING, (uint32_t)(q->binding < 0 ? 0 : q->binding));
    }
    Tok *inst = peek(c)->k == T_ID ? next(c) : NULL;
    expect(c, ';');
    if (inst) {
        Sym *s = addsym(c, inst->s, inst->len);
        s->kind = SK_VAR;
        s->ptr = var;
        s->sc = sc;
        s->t.b = B_STRUCT;
        s->t.st = bi;
        s->lay = (uint8_t)bk->lay;
        s->ro = q->storage != Q_BUFFER;
    } else
        for (int i = 0; i < bk->nm; i++) {
            Sym *s = addsym(c, bk->m[i].s, bk->m[i].len);
            s->kind = SK_MEMBER;
            s->ptr = var;
            s->sc = sc;
            s->t = bk->m[i].t;
            s->prec = bk->m[i].prec;
            s->ro = bk->m[i].ro;
            s->lay = (uint8_t)bk->lay;
            s->member = i;
        }
}
static void global_var(Ctx *c, Quals *q, Type t, Tok *name) {
    uint32_t sc;
    if (q->storage == Q_IN) sc = SC_INPUT;
    else if (q->storage == Q_OUT) sc = SC_OUTPUT;
    else if (q->storage == Q_UNIFORM && t.b == B_SAMP) sc = SC_UNIFORMCONSTANT;
    else die(c, name->line, "unsupported global '%.*s' (only in, out and sampler uniforms)", name->len, name->s);
    if (t.b == B_VOID || (t.b == B_SAMP) != (sc == SC_UNIFORMCONSTANT)) die(c, name->line, "bad global type");
    uint8_t prec = declprec(c, t, q->prec);
    uint32_t id = gvar(c, t, sc);
    if (sc == SC_INPUT || sc == SC_OUTPUT) {
        if (q->loc < 0) die(c, name->line, "'%.*s' needs a location", name->len, name->s);
        ins(&c->deco, OpDecorate, 3, id, D_LOCATION, (uint32_t)q->loc);
        if (q->flat || (c->frag && sc == SC_INPUT && (t.b == B_INT || t.b == B_UINT)))
            ins(&c->deco, OpDecorate, 2, id, D_FLAT);
        add_iface(c, id);
    } else {
        ins(&c->deco, OpDecorate, 3, id, D_SET, (uint32_t)q->set);
        ins(&c->deco, OpDecorate, 3, id, D_BINDING, (uint32_t)(q->binding < 0 ? 0 : q->binding));
    }
    relax(c, id, t, prec);
    Sym *s = addsym(c, name->s, name->len);
    s->kind = SK_VAR;
    s->ptr = id;
    s->sc = sc;
    s->t = t;
    s->prec = prec;
    s->ro = sc != SC_OUTPUT;
}
static void gen_main(Ctx *c, Node *body) {
    if (c->have_main) die(c, body->line, "main defined twice");
    c->have_main = true;
    c->nglob = c->nsym;
    c->entry = nid(c);
    c->cur = c->entry;
    c->term = false;
    stmt(c, body);
    if (!c->term) {
        ins(fb(c), OpReturn, 0);
        c->term = true;
    }
}
static void external(Ctx *c) {
    Tok *t = peek(c);
    if (accept(c, ';')) return;
    if (tis(t, "precision")) {
        next(c);
        int p = prec_kw(next(c));
        Type pt;
        Tok *tn = next(c);
        if (!p || !type_name(tn, &pt)) die(c, t->line, "bad precision statement");
        expect(c, ';');
        if (pt.b == B_FLOAT && pt.n == 1 && !pt.m) c->defprec_f = (uint8_t)p;
        else if (pt.b == B_INT && pt.n == 1) c->defprec_i = (uint8_t)p;
        return;
    }
    Quals q;
    quals(c, &q);
    Type tt;
    if ((q.storage == Q_UNIFORM || q.storage == Q_BUFFER) && peek(c)->k == T_ID && !type_name(peek(c), &tt) &&
        isp(peek2(c), '{')) {
        global_block(c, &q, next(c));
        return;
    }
    Tok *tn = next(c);
    if (!type_name(tn, &tt)) die(c, tn->line, "type expected before '%.*s'", tn->len, tn->s);
    Tok *name = expect_id(c);
    if (accept(c, '(')) {
        Func *f = alloc(c, sizeof *f);
        f->ret = tt;
        f->rprec = declprec(c, tt, q.prec);
        if (tis(peek(c), "void") && isp(peek2(c), ')')) next(c);
        while (!accept(c, ')')) {
            if (f->np == 8) die(c, name->line, "too many parameters");
            Quals pq;
            quals(c, &pq);
            Param *p = &f->p[f->np++];
            Tok *pt = next(c);
            if (!type_name(pt, &p->t) || p->t.b == B_VOID) die(c, pt->line, "bad parameter type");
            p->prec = declprec(c, p->t, pq.prec);
            p->q = (uint8_t)(pq.storage == Q_OUT ? 1 : pq.storage == Q_INOUT ? 2 : 0);
            if (peek(c)->k == T_ID) {
                Tok *pn = next(c);
                p->s = pn->s;
                p->len = pn->len;
            }
            if (isp(peek(c), '[')) die(c, pt->line, "array parameters are not supported");
            if (!isp(peek(c), ')')) expect(c, ',');
        }
        if (accept(c, ';')) return; /* a prototype */
        expect(c, '{');
        f->body = block(c);
        if (name->len == 4 && !memcmp(name->s, "main", 4)) {
            if (tt.b != B_VOID || f->np) die(c, name->line, "main must be void main()");
            gen_main(c, f->body);
            return;
        }
        Sym *y = NULL;
        for (int i = 0; i < c->nsym; i++)
            if (c->syms[i].kind == SK_FUNC && c->syms[i].len == name->len &&
                !memcmp(c->syms[i].s, name->s, (size_t)name->len))
                y = &c->syms[i];
        if (!y) {
            y = addsym(c, name->s, name->len);
            y->kind = SK_FUNC;
        }
        f->next = y->fn;
        y->fn = f;
        return;
    }
    for (;;) {
        tt.arr = array_suffix(c, false);
        if (isp(peek(c), '=')) die(c, name->line, "global initializers are not supported");
        global_var(c, &q, tt, name);
        tt.arr = 0;
        if (!accept(c, ',')) break;
        name = expect_id(c);
    }
    expect(c, ';');
}

/* ---- entry ----------------------------------------------------------------------------- */
bool glsl_spv(const char *src, bool fragment, uint32_t **words, size_t *nwords, char *err, size_t errlen) {
    Ctx *c = calloc(1, sizeof *c);
    if (!c) return false;
    char dummy[1];
    c->err = err && errlen ? err : dummy;
    c->errlen = err && errlen ? errlen : sizeof dummy;
    c->err[0] = 0;
    c->frag = fragment;
    c->bound = 1;
    c->defprec_f = c->defprec_i = 2;
    *words = NULL;
    *nwords = 0;
    bool ok = false;
    if (!setjmp(c->jb)) {
        c->ext = nid(c);
        c->main_id = nid(c);
        preprocess(c, src);
        while (peek(c)->k != T_EOF) external(c);
        if (!c->have_main) die(c, 0, "no main()");
        uint32_t voidt = tid(c, ty(B_VOID, 1), 0), fnt = nid(c);
        ins(&c->types, OpTypeFunction, 2, fnt, voidt);
        Buf o = {0};
        w(&o, 0x07230203);
        w(&o, 0x00010300); /* SPIR-V 1.3 */
        w(&o, 0);
        w(&o, c->bound);
        w(&o, 0);
        ins(&o, OpCapability, 1, 1u); /* Shader */
        w(&o, (2 + strwords("GLSL.std.450")) << 16 | OpExtInstImport);
        w(&o, c->ext);
        wstr(&o, "GLSL.std.450");
        ins(&o, OpMemoryModel, 2, 0u, 1u); /* Logical GLSL450 */
        w(&o, (3 + strwords("main") + (uint32_t)c->niface) << 16 | OpEntryPoint);
        w(&o, fragment ? 4u : 0u);
        w(&o, c->main_id);
        wstr(&o, "main");
        for (int i = 0; i < c->niface; i++) w(&o, c->iface[i]);
        if (fragment) ins(&o, OpExecutionMode, 2, c->main_id, 7u); /* OriginUpperLeft */
        if (fragment && c->depth_written) ins(&o, OpExecutionMode, 2, c->main_id, 12u); /* DepthReplacing */
        for (size_t i = 0; i < c->deco.n; i++) w(&o, c->deco.w[i]);
        for (size_t i = 0; i < c->types.n; i++) w(&o, c->types.w[i]);
        ins(&o, OpFunction, 4, voidt, c->main_id, 0u, fnt);
        ins(&o, OpLabel, 1, c->entry);
        for (size_t i = 0; i < c->fvars.n; i++) w(&o, c->fvars.w[i]);
        for (size_t i = 0; i < c->fbody.n; i++) w(&o, c->fbody.w[i]);
        ins(&o, OpFunctionEnd, 0);
        o.w[3] = c->bound;
        *words = o.w;
        *nwords = o.n;
        ok = true;
    }
    free(c->deco.w);
    free(c->types.w);
    free(c->fvars.w);
    free(c->fbody.w);
    free(c->tys);
    free(c->ptrs);
    free(c->ks);
    free(c->syms);
    free(c->pn);
    free(c->rx);
    for (Arena *a = c->arena; a;) {
        Arena *nx = a->next;
        free(a);
        a = nx;
    }
    free(c);
    return ok;
}
