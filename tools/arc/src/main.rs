// List / extract SNK Type X2 `gamediskimg.arc` archives (KOF XII / XIII era NGLU engine).
//
// Format (little-endian):
//     u32 count
//     count x { u32 name_len; char name[name_len]; u32 offset; u32 size; u32 flags }
//     file data (offsets are absolute)
//
// `*.z` entries are zlib-compressed:
//     u32 raw_total; repeat { u32 raw_chunk; u32 comp_chunk; u8 zlib[comp_chunk] }
// `extract --decompress` writes them without the `.z` suffix.
//
// Usage:
//     arc list    <gamediskimg.arc>
//     arc extract [--decompress] <gamediskimg.arc> <out_dir> [substring-filter]
//     arc locate  <gamediskimg.arc>   (hex offsets on stdin -> entry names, first hit order)
use std::fs::File;
use std::io::{BufRead, BufReader, Read, Seek, SeekFrom};
use std::path::{Component, Path, PathBuf};
use std::process::ExitCode;

struct Entry {
    name: String,
    off: u32,
    size: u32,
    flags: u32,
}

fn rd32(f: &mut impl Read) -> Result<u32, String> {
    let mut b = [0u8; 4];
    f.read_exact(&mut b).map_err(|_| "truncated index".to_string())?;
    Ok(u32::from_le_bytes(b))
}

fn read_index(f: &mut impl Read) -> Result<Vec<Entry>, String> {
    let count = rd32(f)?;
    let mut out = Vec::new();
    for _ in 0..count {
        let n = rd32(f)?;
        if n > 4096 {
            return Err("bad name length".into());
        }
        let mut name = vec![0u8; n as usize];
        f.read_exact(&mut name).map_err(|_| "truncated index".to_string())?;
        let (off, size, flags) = (rd32(f)?, rd32(f)?, rd32(f)?);
        out.push(Entry { name: String::from_utf8_lossy(&name).into_owned(), off, size, flags });
    }
    Ok(out)
}

fn decompress_z(d: &[u8]) -> Result<Vec<u8>, String> {
    let u32at = |p: usize| -> Result<u32, String> {
        d.get(p..p + 4)
            .map(|b| u32::from_le_bytes(b.try_into().unwrap()))
            .ok_or_else(|| "truncated .z stream".to_string())
    };
    let total = u32at(0)? as usize;
    let mut out = Vec::with_capacity(total);
    let mut pos = 4;
    while out.len() < total && pos < d.len() {
        let (raw, comp) = (u32at(pos)? as usize, u32at(pos + 4)? as usize);
        pos += 8;
        if pos + comp > d.len() {
            return Err("truncated .z chunk".into());
        }
        let at = out.len();
        out.resize(at + raw, 0);
        let mut z = flate2::Decompress::new(true);
        let st = z.decompress(&d[pos..pos + comp], &mut out[at..], flate2::FlushDecompress::Finish);
        if !matches!(st, Ok(flate2::Status::StreamEnd)) || z.total_out() as usize != raw {
            return Err("zlib chunk error".into());
        }
        pos += comp;
    }
    if out.len() != total {
        return Err("total size mismatch".into());
    }
    Ok(out)
}

/// Refuses names that would escape out_dir.
fn safe_join(root: &Path, name: &str) -> Result<PathBuf, String> {
    let name = name.replace('\\', "/");
    let mut p = root.to_path_buf();
    let mut depth = 0usize;
    for c in Path::new(&name).components() {
        match c {
            Component::Normal(s) => {
                p.push(s);
                depth += 1;
            }
            Component::CurDir => {}
            Component::ParentDir if depth > 0 => {
                p.pop();
                depth -= 1;
            }
            _ => return Err(format!("unsafe path in archive: {name}")),
        }
    }
    if depth == 0 {
        return Err(format!("unsafe path in archive: {name}"));
    }
    Ok(p)
}

fn run(args: &[String], decompress: bool) -> Result<(), String> {
    let mut f = File::open(&args[1]).map_err(|_| format!("cannot open {}", args[1]))?;
    let entries = read_index(&mut BufReader::new(&mut f))?;
    if args[0] == "locate" {
        let mut seen = vec![false; entries.len()];
        for line in std::io::stdin().lock().lines() {
            let line = line.map_err(|e| e.to_string())?;
            let t = line.trim();
            let t = t.strip_prefix("0x").or_else(|| t.strip_prefix("0X")).unwrap_or(t);
            let end = t.find(|c: char| !c.is_ascii_hexdigit()).unwrap_or(t.len());
            let off = u64::from_str_radix(&t[..end], 16).unwrap_or(0);
            if let Some(i) = entries.iter().position(|e| off >= e.off as u64 && off < e.off as u64 + e.size as u64) {
                if !seen[i] {
                    println!("{}", entries[i].name);
                }
                seen[i] = true;
            }
        }
        return Ok(());
    }
    if args[0] == "list" {
        for e in &entries {
            println!("0x{:08x} {:10} 0x{:04x} {}", e.off, e.size, e.flags, e.name);
        }
        eprintln!("# {} entries", entries.len());
        return Ok(());
    }
    let out = std::path::absolute(&args[2]).map_err(|e| e.to_string())?;
    let filt = args.get(3).map(String::as_str).unwrap_or("");
    let mut n = 0;
    for e in &entries {
        if !filt.is_empty() && !e.name.contains(filt) {
            continue;
        }
        let mut data = vec![0u8; e.size as usize];
        f.seek(SeekFrom::Start(e.off as u64))
            .and_then(|_| f.read_exact(&mut data))
            .map_err(|_| format!("truncated: {}", e.name))?;
        let mut name = e.name.as_str();
        if decompress && name.len() > 2 && name.ends_with(".z") {
            data = decompress_z(&data)?;
            name = &name[..name.len() - 2];
        }
        let p = safe_join(&out, name)?;
        if let Some(dir) = p.parent() {
            std::fs::create_dir_all(dir).map_err(|e| format!("{}: {e}", dir.display()))?;
        }
        std::fs::write(&p, &data).map_err(|e| format!("{}: {e}", p.display()))?;
        n += 1;
    }
    eprintln!("extracted {n} files to {}", out.display());
    Ok(())
}

fn main() -> ExitCode {
    let mut args = Vec::new();
    let mut decompress = false;
    for a in std::env::args().skip(1) {
        if a == "--decompress" {
            decompress = true;
        } else {
            args.push(a);
        }
    }
    if args.len() < 2
        || !["list", "extract", "locate"].contains(&args[0].as_str())
        || (args[0] == "extract" && args.len() < 3)
    {
        eprintln!(
            "usage: arc list <gamediskimg.arc>\n       arc extract [--decompress] <gamediskimg.arc> <out_dir> [filter]\n       \
             arc locate <gamediskimg.arc>   (hex offsets on stdin -> entry names, first hit order)"
        );
        return ExitCode::from(1);
    }
    match run(&args, decompress) {
        Ok(()) => ExitCode::SUCCESS,
        Err(e) => {
            eprintln!("arc: {e}");
            ExitCode::from(1)
        }
    }
}
