// SSE / SSE2 / MMX lifting.
//
// Vector registers live in c->xmm[i] and c->mm[i] (both X2Vec; MMX uses the
// low 8 bytes). Each handler loads its source into a temporary `s`, operates on
// a copy `r` of the destination and writes `r` back, so src==dst aliasing is
// trivially correct.
use crate::cs::{Insn, Op};
use crate::lift::{unsup, Lifter, R};

/// the template once per lane, "{k}" replaced with the lane index
fn lanes(n: usize, tmpl: &str) -> String {
    let mut out = String::new();
    for k in 0..n {
        out += &tmpl.replace("{k}", &k.to_string());
        out += " ";
    }
    out
}

fn cmp_pred(p: &str) -> Option<&'static str> {
    Some(match p {
        "eq" => "a==b",
        "lt" => "a<b",
        "le" => "a<=b",
        "unord" => "a!=a||b!=b",
        "neq" => "!(a==b)",
        "nlt" => "!(a<b)",
        "nle" => "!(a<=b)",
        "ord" => "a==a&&b==b",
        _ => return None,
    })
}

/// simple two-operand handlers: body, and the source load size (0 = operand size)
fn simple(m: &str) -> Option<(String, i32)> {
    let s = |b: &str, n: i32| Some((b.to_string(), n));
    let l = |k: usize, b: &str| Some((lanes(k, b), 0));
    match m {
        "maxps" => l(4, "r.f[{k}]=r.f[{k}]>s.f[{k}]?r.f[{k}]:s.f[{k}];"),
        "minps" => l(4, "r.f[{k}]=r.f[{k}]<s.f[{k}]?r.f[{k}]:s.f[{k}];"),
        "maxss" => s("r.f[0]=r.f[0]>s.f[0]?r.f[0]:s.f[0];", 4),
        "minss" => s("r.f[0]=r.f[0]<s.f[0]?r.f[0]:s.f[0];", 4),
        "maxsd" => s("r.d[0]=r.d[0]>s.d[0]?r.d[0]:s.d[0];", 8),
        "minsd" => s("r.d[0]=r.d[0]<s.d[0]?r.d[0]:s.d[0];", 8),
        "sqrtps" => l(4, "r.f[{k}]=x2_sqrtf(s.f[{k}]);"),
        "sqrtss" => s("r.f[0]=x2_sqrtf(s.f[0]);", 4),
        "sqrtsd" => s("r.d[0]=x2_sqrt(s.d[0]);", 8),
        "rcpps" => l(4, "r.f[{k}]=1.0f/s.f[{k}];"),
        "rcpss" => s("r.f[0]=1.0f/s.f[0];", 4),
        "rsqrtps" => l(4, "r.f[{k}]=1.0f/sqrtf(s.f[{k}]);"),
        "rsqrtss" => s("r.f[0]=1.0f/sqrtf(s.f[0]);", 4),
        "unpcklps" => s("r.u[3]=s.u[1]; r.u[2]=r.u[1]; r.u[1]=s.u[0];", 0),
        "unpckhps" => s("r.u[0]=r.u[2]; r.u[1]=s.u[2]; r.u[2]=r.u[3]; r.u[3]=s.u[3];", 0),
        "unpcklpd" => s("r.q[1]=s.q[0];", 0),
        "unpckhpd" => s("r.q[0]=r.q[1]; r.q[1]=s.q[1];", 0),
        "movhlps" => s("r.q[0]=s.q[1];", 0),
        "movlhps" => s("r.q[1]=s.q[0];", 0),
        "cvtps2pd" => s("r.d[1]=(f64)s.f[1]; r.d[0]=(f64)s.f[0];", 8),
        "cvtpd2ps" => s("r.f[0]=(f32)s.d[0]; r.f[1]=(f32)s.d[1]; r.q[1]=0;", 0),
        "cvtss2sd" => s("r.d[0]=(f64)s.f[0];", 4),
        "cvtsd2ss" => s("r.f[0]=(f32)s.d[0];", 8),
        "cvtdq2ps" => l(4, "r.f[{k}]=(f32)s.i[{k}];"),
        "cvtdq2pd" => s("r.d[1]=(f64)s.i[1]; r.d[0]=(f64)s.i[0];", 8),
        "cvtps2dq" => l(4, "r.i[{k}]=x2_cvt_f2i(c,s.f[{k}]);"),
        "cvttps2dq" => l(4, "r.i[{k}]=x2_cvtt_f2i(s.f[{k}]);"),
        "cvtpi2ps" => s("r.f[0]=(f32)s.i[0]; r.f[1]=(f32)s.i[1];", 8),
        "cvtps2pi" => s("r.i[0]=x2_cvt_f2i(c,s.f[0]); r.i[1]=x2_cvt_f2i(c,s.f[1]);", 8),
        "cvttps2pi" => s("r.i[0]=x2_cvtt_f2i(s.f[0]); r.i[1]=x2_cvtt_f2i(s.f[1]);", 8),
        "andps" | "andpd" | "pand" => l(2, "r.q[{k}]&=s.q[{k}];"),
        "orps" | "orpd" | "por" => l(2, "r.q[{k}]|=s.q[{k}];"),
        "xorps" | "xorpd" | "pxor" => l(2, "r.q[{k}]^=s.q[{k}];"),
        "andnps" | "andnpd" | "pandn" => l(2, "r.q[{k}]=~r.q[{k}]&s.q[{k}];"),
        "paddd" => l(4, "r.u[{k}]+=s.u[{k}];"),
        "psubd" => l(4, "r.u[{k}]-=s.u[{k}];"),
        "paddq" => l(2, "r.q[{k}]+=s.q[{k}];"),
        "psubq" => l(2, "r.q[{k}]-=s.q[{k}];"),
        "paddw" => l(8, "r.w[{k}]+=s.w[{k}];"),
        "psubw" => l(8, "r.w[{k}]-=s.w[{k}];"),
        "pcmpeqd" => l(4, "r.u[{k}]=r.u[{k}]==s.u[{k}]?~0u:0;"),
        "pcmpgtw" => l(8, "r.w[{k}]=r.sw[{k}]>s.sw[{k}]?0xffff:0;"),
        "pmaxsw" => l(8, "r.sw[{k}]=r.sw[{k}]>s.sw[{k}]?r.sw[{k}]:s.sw[{k}];"),
        "punpcklbw" => s("x2_punpckl(&r,&s,1,VW);", 0),
        "punpckhbw" => s("x2_punpckh(&r,&s,1,VW);", 0),
        "punpcklwd" => s("x2_punpckl(&r,&s,2,VW);", 0),
        "punpckhwd" => s("x2_punpckh(&r,&s,2,VW);", 0),
        "punpckldq" => s("x2_punpckl(&r,&s,4,VW);", 0),
        "punpckhdq" => s("x2_punpckh(&r,&s,4,VW);", 0),
        "punpcklqdq" => s("r.q[1]=s.q[0];", 0),
        "punpckhqdq" => s("r.q[0]=r.q[1]; r.q[1]=s.q[1];", 0),
        "packssdw" => s("x2_packssdw(&r,&s,VW);", 0),
        "packuswb" => s("x2_packuswb(&r,&s,VW);", 0),
        // saturating and averaging byte / word arithmetic (MMX / SSE2 video code)
        "paddusb" => l(16, "{ u32 v=(u32)r.b[{k}]+s.b[{k}]; r.b[{k}]=(u8)(v>255?255:v); }"),
        "psubusb" => l(16, "r.b[{k}]=r.b[{k}]>s.b[{k}]?(u8)(r.b[{k}]-s.b[{k}]):0;"),
        "paddusw" => l(8, "{ u32 v=(u32)r.w[{k}]+s.w[{k}]; r.w[{k}]=(u16)(v>65535?65535:v); }"),
        "psubusw" => l(8, "r.w[{k}]=r.w[{k}]>s.w[{k}]?(u16)(r.w[{k}]-s.w[{k}]):0;"),
        "paddsw" => l(8, "r.sw[{k}]=x2_sat16((s32)r.sw[{k}]+s.sw[{k}]);"),
        "psubsw" => l(8, "r.sw[{k}]=x2_sat16((s32)r.sw[{k}]-s.sw[{k}]);"),
        "paddb" => l(16, "r.b[{k}]+=s.b[{k}];"),
        "psubb" => l(16, "r.b[{k}]-=s.b[{k}];"),
        "pavgb" => l(16, "r.b[{k}]=(u8)(((u32)r.b[{k}]+s.b[{k}]+1)>>1);"),
        "pavgw" => l(8, "r.w[{k}]=(u16)(((u32)r.w[{k}]+s.w[{k}]+1)>>1);"),
        "pmullw" => l(8, "r.w[{k}]=(u16)((s32)r.sw[{k}]*s.sw[{k}]);"),
        "pmulhw" => l(8, "r.w[{k}]=(u16)(((s32)r.sw[{k}]*s.sw[{k}])>>16);"),
        "pmulhuw" => l(8, "r.w[{k}]=(u16)(((u32)r.w[{k}]*s.w[{k}])>>16);"),
        "pmaddwd" => l(4, "r.i[{k}]=(s32)r.sw[2*{k}]*s.sw[2*{k}]+(s32)r.sw[2*{k}+1]*s.sw[2*{k}+1];"),
        _ => None,
    }
}

// shifts by immediate or by register/memory count: lanes, expression
fn shift(m: &str) -> Option<(usize, &'static str)> {
    Some(match m {
        "psrlq" => (2, "r.q[{k}]=n>63?0:r.q[{k}]>>n;"),
        "psllq" => (2, "r.q[{k}]=n>63?0:r.q[{k}]<<n;"),
        "psrld" => (4, "r.u[{k}]=n>31?0:r.u[{k}]>>n;"),
        "pslld" => (4, "r.u[{k}]=n>31?0:r.u[{k}]<<n;"),
        "psrad" => (4, "r.i[{k}]=r.i[{k}]>>(n>31?31:n);"),
        "psrlw" => (8, "r.w[{k}]=n>15?0:r.w[{k}]>>n;"),
        "psllw" => (8, "r.w[{k}]=n>15?0:r.w[{k}]<<n;"),
        "psraw" => (8, "r.sw[{k}]=r.sw[{k}]>>(n>15?15:n);"),
        _ => return None,
    })
}

impl Lifter<'_> {
    /// vector register name -> (C lvalue, width in bytes); "" for anything else
    fn vreg(&self, op: &Op) -> (String, Option<i32>) {
        if !op.is_reg() {
            return (String::new(), None);
        }
        let n = self.rn(op.reg());
        if let Some(i) = n.strip_prefix("xmm") {
            return (format!("c->xmm[{i}]"), Some(16));
        }
        if let Some(i) = n.strip_prefix("mm") {
            return (format!("c->mm[{i}]"), Some(8));
        }
        (String::new(), None)
    }

    fn vload(&self, op: &Op, size: i32) -> R<String> {
        if op.is_reg() {
            let (r, _) = self.vreg(op);
            if !r.is_empty() {
                return Ok(format!("X2Vec s={r};"));
            }
            return Ok(format!("X2Vec s={{0}}; s.u[0]={};", self.rd(op, 0)?));
        }
        if op.is_mem() {
            let n = if size != 0 { size } else { op.size() };
            return Ok(format!("X2Vec s={{0}}; LDV(&s,{},{n});", self.ea(op, true)?));
        }
        unsup("vec src")
    }

    fn vdst(&self, op: &Op) -> R<(String, String)> {
        if op.is_reg() {
            let (r, _) = self.vreg(op);
            if r.is_empty() {
                return unsup("vec dst gpr");
            }
            return Ok((format!("X2Vec r={r};"), format!("{r}=r;")));
        }
        let e = self.ea(op, true)?;
        Ok((
            format!("X2Vec r={{0}}; LDV(&r,{e},{});", op.size()),
            format!("STV({},&r,{});", self.ea(op, true)?, op.size()),
        ))
    }

    pub(crate) fn lift_vec(&self, m: &str, d: &Insn, l: &mut Vec<String>) -> R<bool> {
        let o = d.ops();
        let op2 = |l: &mut Vec<String>, body: &str, n: i32| -> R<bool> {
            let (pre, post) = self.vdst(&o[0])?;
            l.push(format!("{{ {} {pre} {body} {post} }}", self.vload(&o[1], n)?));
            Ok(true)
        };

        // packed / scalar float arithmetic
        for (k, sym) in [("add", "+"), ("sub", "-"), ("mul", "*"), ("div", "/")] {
            if let Some(kind) = m.strip_prefix(k) {
                match kind {
                    "ps" => return op2(l, &lanes(4, &format!("r.f[{{k}}]=r.f[{{k}}]{sym}s.f[{{k}}];")), 0),
                    "ss" => return op2(l, &format!("r.f[0]=r.f[0]{sym}s.f[0];"), 4),
                    "pd" => return op2(l, &lanes(2, &format!("r.d[{{k}}]=r.d[{{k}}]{sym}s.d[{{k}}];")), 0),
                    "sd" => return op2(l, &format!("r.d[0]=r.d[0]{sym}s.d[0];"), 8),
                    _ => {}
                }
            }
        }

        if let Some((mut body, n)) = simple(m) {
            if body.contains("VW") {
                let w = self.vreg(&o[0]).1.unwrap_or(16);
                body = body.replacen("VW", &w.to_string(), 1);
            }
            return op2(l, &body, n);
        }

        if let Some((k, expr)) = shift(m) {
            let (pre, post) = self.vdst(&o[0])?;
            let n =
                if o[1].is_imm() { format!("u64 n={};", o[1].imm()) } else { self.vload(&o[1], 8)? + " u64 n=s.q[0];" };
            l.push(format!("{{ {n} {pre} {} {post} }}", lanes(k, expr)));
            return Ok(true);
        }

        // full-width moves
        if matches!(
            m,
            "movaps" | "movups" | "movapd" | "movupd" | "movdqa" | "movdqu" | "movntps" | "movntdq" | "lddqu"
        ) {
            if o[0].is_mem() {
                l.push(format!("{{ {} STV({},&s,16); }}", self.vload(&o[1], 0)?, self.ea(&o[0], true)?));
            } else {
                l.push(format!("{{ {} {}=s; }}", self.vload(&o[1], 0)?, self.vreg(&o[0]).0));
            }
            return Ok(true);
        }
        // partial-width moves
        let pmov = match m {
            "movss" | "movd" => Some(4),
            "movsd" | "movq" | "movntq" | "movlps" | "movlpd" | "movhps" | "movhpd" => Some(8),
            _ => None,
        };
        if let Some(n) = pmov {
            let hi = m == "movhps" || m == "movhpd";
            let (ra, wa) = self.vreg(&o[0]);
            let (rb, _) = self.vreg(&o[1]);
            let wa = wa.unwrap_or(0);
            if o[0].is_mem() {
                // store
                if rb.is_empty() {
                    return unsup("vec store src");
                }
                l.push(format!("STV({},(X2Vec*)({rb}.b+{}),{n});", self.ea(&o[0], true)?, if hi { 8 } else { 0 }));
            } else if ra.is_empty() {
                // movd r32, xmm/mm
                l.push(self.wr(&o[0], &format!("{rb}.u[0]"))?);
            } else if hi {
                l.push(format!("LDV((X2Vec*)({ra}.b+8),{},8);", self.ea(&o[1], true)?));
            } else if o[1].is_mem() {
                if m == "movlps" || m == "movlpd" {
                    l.push(format!("LDV(&{ra},{},8);", self.ea(&o[1], true)?));
                } else {
                    l.push(format!("{{ X2Vec s={{0}}; LDV(&s,{},{n}); {ra}=s; }}", self.ea(&o[1], true)?));
                }
            } else if rb.is_empty() {
                // movd xmm/mm, r32
                l.push(format!("{{ X2Vec s={{0}}; s.u[0]={}; {ra}=s; }}", self.rd(&o[1], 0)?));
            } else if m == "movss" {
                l.push(format!("{ra}.u[0]={rb}.u[0];"));
            } else if m == "movsd" {
                l.push(format!("{ra}.q[0]={rb}.q[0];"));
            } else if wa == 16 {
                // movq xmm, xmm/mm zero-extends
                l.push(format!("{{ X2Vec s={{0}}; s.q[0]={rb}.q[0]; {ra}=s; }}"));
            } else {
                l.push(format!("{ra}.q[0]={rb}.q[0];"));
            }
            return Ok(true);
        }
        if matches!(m, "movmskps" | "movmskpd" | "pmovmskb") {
            let (r, w) = self.vreg(&o[1]);
            let w = w.unwrap_or(16);
            let e = match m {
                "movmskps" => format!("(({r}.u[0]>>31)|(({r}.u[1]>>31)<<1)|(({r}.u[2]>>31)<<2)|(({r}.u[3]>>31)<<3))"),
                "movmskpd" => format!("(u32)(({r}.q[0]>>63)|(({r}.q[1]>>63)<<1))"),
                _ => format!("x2_pmovmskb(&{r},{w})"),
            };
            l.push(self.wr(&o[0], &e)?);
            return Ok(true);
        }
        if matches!(m, "shufps" | "pshufd" | "shufpd" | "pshufw" | "pshuflw" | "pshufhw") {
            let (pre, post) = self.vdst(&o[0])?;
            let body = match m {
                "shufps" => {
                    "X2Vec t=r; r.u[0]=t.u[i&3]; r.u[1]=t.u[(i>>2)&3]; r.u[2]=s.u[(i>>4)&3]; r.u[3]=s.u[(i>>6)&3];"
                }
                "pshufd" => "r.u[0]=s.u[i&3]; r.u[1]=s.u[(i>>2)&3]; r.u[2]=s.u[(i>>4)&3]; r.u[3]=s.u[(i>>6)&3];",
                "pshuflw" => {
                    "r.w[0]=s.w[i&3]; r.w[1]=s.w[(i>>2)&3]; r.w[2]=s.w[(i>>4)&3]; r.w[3]=s.w[(i>>6)&3]; r.q[1]=s.q[1];"
                }
                "pshufhw" => {
                    "r.q[0]=s.q[0]; r.w[4]=s.w[4+(i&3)]; r.w[5]=s.w[4+((i>>2)&3)]; r.w[6]=s.w[4+((i>>4)&3)]; \
                     r.w[7]=s.w[4+((i>>6)&3)];"
                }
                "shufpd" => "X2Vec t=r; r.q[0]=t.q[i&1]; r.q[1]=s.q[(i>>1)&1];",
                _ => "r.w[0]=s.w[i&3]; r.w[1]=s.w[(i>>2)&3]; r.w[2]=s.w[(i>>4)&3]; r.w[3]=s.w[(i>>6)&3];",
            };
            let src = self.vload(&o[1], if m == "pshufw" { 8 } else { 0 })?;
            l.push(format!("{{ {src} {pre} u32 i={}; {body} {post} }}", o[2].imm()));
            return Ok(true);
        }
        if m == "pextrw" {
            let (r, w) = self.vreg(&o[1]);
            let w = w.unwrap_or(16);
            l.push(self.wr(&o[0], &format!("{r}.w[{}]", o[2].imm() & if w == 16 { 7 } else { 3 }))?);
            return Ok(true);
        }
        if m == "pinsrw" {
            let (r, w) = self.vreg(&o[0]);
            let w = w.unwrap_or(16);
            let src = if o[1].is_mem() { self.rd(&o[1], 2)? } else { format!("(u16){}", self.rd(&o[1], 0)?) };
            l.push(format!("{r}.w[{}]={src};", o[2].imm() & if w == 16 { 7 } else { 3 }));
            return Ok(true);
        }
        if matches!(m, "comiss" | "ucomiss" | "comisd" | "ucomisd") {
            let ss = m.ends_with("ss");
            let t = if ss { "f" } else { "d" };
            let src = self.vload(&o[1], if ss { 4 } else { 8 })?;
            l.push(format!("{{ {src} FCOMI_SSE({}.{t}[0],s.{t}[0]); }}", self.vreg(&o[0]).0));
            return Ok(true);
        }
        if m.starts_with("cmp") && m.len() > 5 {
            let kind = &m[m.len() - 2..];
            if let Some(c) = cmp_pred(&m[3..m.len() - 2]) {
                match kind {
                    "ps" => {
                        return op2(
                            l,
                            &lanes(4, &format!("{{ f32 a=r.f[{{k}}], b=s.f[{{k}}]; r.u[{{k}}]=({c})?~0u:0; }}")),
                            0,
                        )
                    }
                    "ss" => return op2(l, &format!("{{ f32 a=r.f[0], b=s.f[0]; r.u[0]=({c})?~0u:0; }}"), 4),
                    "pd" => {
                        return op2(
                            l,
                            &lanes(2, &format!("{{ f64 a=r.d[{{k}}], b=s.d[{{k}}]; r.q[{{k}}]=({c})?~0ull:0; }}")),
                            0,
                        )
                    }
                    "sd" => return op2(l, &format!("{{ f64 a=r.d[0], b=s.d[0]; r.q[0]=({c})?~0ull:0; }}"), 8),
                    _ => {}
                }
            }
        }
        if m == "cvtsi2ss" || m == "cvtsi2sd" {
            let ss = m.ends_with("ss");
            l.push(format!(
                "{}.{}[0]=({})(s32){};",
                self.vreg(&o[0]).0,
                if ss { "f" } else { "d" },
                if ss { "f32" } else { "f64" },
                self.rd(&o[1], 4)?
            ));
            return Ok(true);
        }
        if matches!(m, "cvttss2si" | "cvttsd2si" | "cvtss2si" | "cvtsd2si") {
            let ss = m.contains("ss2si"); // cvt[t]ss2si vs cvt[t]sd2si
            let t = if ss { "f" } else { "d" };
            let conv = if m.starts_with("cvtt") {
                format!("x2_cvtt_f2i(s.{t}[0])")
            } else {
                format!("x2_cvt_f2i(c,s.{t}[0])")
            };
            let src = self.vload(&o[1], if ss { 4 } else { 8 })?;
            l.push(format!("{{ {src} {} }}", self.wr(&o[0], &format!("(u32){conv}"))?));
            return Ok(true);
        }
        Ok(false)
    }
}
