// Minimal PE32 loader: maps sections into a flat image and reads the import
// and TLS directories. Only what the recompiler needs; no relocations (the
// Type X2 executables are linked at a fixed base without .reloc).
use std::collections::BTreeMap;

pub struct Section {
    #[allow(dead_code)]
    pub name: String,
    pub start: u32, // VA range, end exclusive (virtual size)
    pub end: u32,
    pub exec: bool,
    #[allow(dead_code)]
    pub write: bool,
}

pub struct Import {
    pub dll: String,
    pub name: String, // "#<ordinal>" for ordinal imports
}

#[derive(Default)]
pub struct Image {
    pub base: u32,
    pub size: u32,
    pub entry: u32,
    pub mem: Vec<u8>, // indexed by VA - base
    pub sections: Vec<Section>,
    pub imports: BTreeMap<u32, Import>, // IAT slot VA -> import
    pub tls_callbacks: Vec<u32>,
}

impl Image {
    pub fn in_image(&self, va: u32) -> bool {
        va >= self.base && va - self.base < self.size
    }
    pub fn section_at(&self, va: u32) -> Option<&Section> {
        self.sections.iter().find(|s| va >= s.start && va < s.end)
    }
    pub fn is_code(&self, va: u32) -> bool {
        self.section_at(va).is_some_and(|s| s.exec)
    }
    /// bytes available from va to the end of the image (for decoding)
    pub fn avail(&self, va: u32) -> usize {
        if self.in_image(va) {
            (self.size - (va - self.base)) as usize
        } else {
            0
        }
    }
    /// the image from va on (empty outside it)
    pub fn bytes(&self, va: u32) -> &[u8] {
        if self.in_image(va) {
            &self.mem[(va - self.base) as usize..]
        } else {
            &[]
        }
    }
    /// up to 16 bytes at va: what one x86 instruction can span
    pub fn code(&self, va: u32) -> &[u8] {
        let b = self.bytes(va);
        &b[..b.len().min(16)]
    }
    pub fn u8(&self, va: u32) -> u8 {
        if self.in_image(va) {
            self.mem[(va - self.base) as usize]
        } else {
            0
        }
    }
    pub fn u32(&self, va: u32) -> u32 {
        if !self.in_image(va) || self.avail(va) < 4 {
            return 0;
        }
        let o = (va - self.base) as usize;
        u32::from_le_bytes(self.mem[o..o + 4].try_into().unwrap())
    }
}

fn rd16(f: &[u8], off: usize) -> Result<u16, String> {
    f.get(off..off + 2).map(|b| u16::from_le_bytes(b.try_into().unwrap())).ok_or_else(past_end)
}
fn rd32(f: &[u8], off: usize) -> Result<u32, String> {
    f.get(off..off + 4).map(|b| u32::from_le_bytes(b.try_into().unwrap())).ok_or_else(past_end)
}
fn past_end() -> String {
    "PE: read past end of file".into()
}

fn cstr(img: &Image, mut va: u32) -> String {
    let mut s = Vec::new();
    while img.in_image(va) && s.len() < 512 {
        let ch = img.u8(va);
        va = va.wrapping_add(1);
        if ch == 0 {
            break;
        }
        s.push(ch);
    }
    String::from_utf8_lossy(&s).into_owned()
}

pub fn load_pe(path: &str) -> Result<Image, String> {
    let f = std::fs::read(path).map_err(|_| format!("cannot open {path}"))?;

    if rd16(&f, 0)? != 0x5A4D {
        return Err("PE: no MZ header".into());
    }
    let nt = rd32(&f, 0x3C)? as usize;
    if rd32(&f, nt)? != 0x00004550 {
        return Err("PE: no PE signature".into());
    }
    let fh = nt + 4;
    if rd16(&f, fh)? != 0x14C {
        return Err("PE: not i386".into());
    }
    let nsec = rd16(&f, fh + 2)?;
    let opt_size = rd16(&f, fh + 16)? as usize;
    let oh = fh + 20;
    if rd16(&f, oh)? != 0x10B {
        return Err("PE: not PE32".into());
    }

    let mut img =
        Image { entry: rd32(&f, oh + 16)?, base: rd32(&f, oh + 28)?, size: rd32(&f, oh + 56)?, ..Default::default() };
    img.entry = img.entry.wrapping_add(img.base);
    let hdr_size = rd32(&f, oh + 60)? as usize;
    let ndirs = rd32(&f, oh + 92)?;
    let dir = |i: u32| -> Result<(u32, u32), String> {
        if i >= ndirs {
            return Ok((0, 0));
        }
        Ok((rd32(&f, oh + 96 + i as usize * 8)?, rd32(&f, oh + 100 + i as usize * 8)?))
    };

    img.mem = vec![0; img.size as usize];
    let n = hdr_size.min(f.len()).min(img.size as usize);
    img.mem[..n].copy_from_slice(&f[..n]);

    let mut sh = oh + opt_size;
    for _ in 0..nsec {
        let raw = f.get(sh..sh + 8).ok_or_else(past_end)?;
        let name = String::from_utf8_lossy(&raw[..raw.iter().position(|&b| b == 0).unwrap_or(8)]).into_owned();
        let mut vsize = rd32(&f, sh + 8)?;
        let rva = rd32(&f, sh + 12)?;
        let raw_size = rd32(&f, sh + 16)?;
        let raw_off = rd32(&f, sh + 20)? as usize;
        let ch = rd32(&f, sh + 36)?;
        if vsize == 0 {
            vsize = raw_size;
        }
        if rva.wrapping_add(vsize) > img.size {
            return Err("PE: section outside image".into());
        }
        let mut n = vsize.min(raw_size) as usize;
        if raw_off + n > f.len() {
            n = f.len().saturating_sub(raw_off);
        }
        img.mem[rva as usize..rva as usize + n].copy_from_slice(&f[raw_off..raw_off + n]);
        img.sections.push(Section {
            name,
            start: img.base + rva,
            end: img.base + rva + vsize,
            exec: ch & 0x20000000 != 0,
            write: ch & 0x80000000 != 0,
        });
        sh += 40;
    }

    // imports
    let (imp_rva, _) = dir(1)?;
    let mut d = img.base.wrapping_add(imp_rva);
    while imp_rva != 0 && img.in_image(d.wrapping_add(19)) {
        let (oft, name_rva, ft) = (img.u32(d), img.u32(d + 12), img.u32(d + 16));
        if oft == 0 && name_rva == 0 && ft == 0 {
            break;
        }
        let dll = cstr(&img, img.base.wrapping_add(name_rva));
        let lookup = if oft != 0 { oft } else { ft };
        let mut i = 0u32;
        loop {
            let t = img.u32(img.base.wrapping_add(lookup).wrapping_add(i * 4));
            if t == 0 {
                break;
            }
            let nm = if t & 0x80000000 != 0 {
                format!("#{}", t & 0xFFFF)
            } else {
                cstr(&img, img.base.wrapping_add(t).wrapping_add(2))
            };
            img.imports.insert(img.base.wrapping_add(ft).wrapping_add(i * 4), Import { dll: dll.clone(), name: nm });
            i += 1;
        }
        d = d.wrapping_add(20);
    }

    // TLS callbacks
    let (tls_rva, _) = dir(9)?;
    if tls_rva != 0 {
        let mut cb = img.u32(img.base.wrapping_add(tls_rva).wrapping_add(12));
        while cb != 0 && img.in_image(cb) {
            let fun = img.u32(cb);
            if fun == 0 {
                break;
            }
            img.tls_callbacks.push(fun);
            cb = cb.wrapping_add(4);
        }
    }
    Ok(img)
}
