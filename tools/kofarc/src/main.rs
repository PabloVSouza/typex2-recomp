// kofarc: list/extract SNK "media.kof" archives (KOF XIII), decrypting TXAC
// entries with the game's TypeXmulti/txac key.
//
// Layout: 256-byte directory records {char name[0xF4]; be32 offset; be32 0;
// be32 size}; the directory runs until the first entry's data.
use std::fs::File;
use std::io::{BufReader, Read, Seek, SeekFrom};
use std::path::Path;
use std::process::ExitCode;

// runtime/src/txac.h
extern "C" {
    fn x2_txac_load_key_blob(blob: *const u8, n: usize) -> bool;
    fn x2_txac_decrypt(buf: *mut u8, n: usize, payload: *mut *mut u8, plen: *mut usize) -> bool;
}

struct Entry {
    name: String,
    off: u32,
    size: u32,
}

fn be32(p: &[u8]) -> u32 {
    u32::from_be_bytes(p[..4].try_into().unwrap())
}

fn read_dir(f: &mut impl Read) -> Vec<Entry> {
    let mut v = Vec::new();
    let mut rec = [0u8; 256];
    let mut end = u64::MAX;
    let mut pos = 0u64;
    while pos + 256 <= end {
        if f.read_exact(&mut rec).is_err() {
            break;
        }
        let len = rec[..0xF4].iter().position(|&b| b == 0).unwrap_or(0xF4);
        let e = Entry {
            name: String::from_utf8_lossy(&rec[..len]).into_owned(),
            off: be32(&rec[0xF4..]),
            size: be32(&rec[0xFC..]),
        };
        if e.name.is_empty() {
            break;
        }
        end = end.min(e.off as u64);
        v.push(e);
        pos += 256;
    }
    v
}

/// the first *.key in the folder that holds a usable key (x2_txac_load_from_dir, portably)
fn load_key(dir: &Path) -> bool {
    let Ok(rd) = std::fs::read_dir(dir) else { return false };
    for e in rd.flatten() {
        let name = e.file_name().to_string_lossy().into_owned();
        if name.len() < 5 || !name.ends_with(".key") {
            continue;
        }
        let Ok(mut blob) = std::fs::read(e.path()) else { continue };
        blob.truncate(4096);
        // SAFETY: pointer and length of the blob
        if unsafe { x2_txac_load_key_blob(blob.as_ptr(), blob.len()) } {
            return true;
        }
    }
    false
}

fn main() -> ExitCode {
    let argv: Vec<String> = std::env::args().collect();
    if argv.len() < 3 || (argv[1] == "extract" && argv.len() < 4) {
        eprintln!(
            "usage: kofarc list <media.kof>\n       kofarc extract <media.kof> <out_dir> [filter]\n\
             TXAC entries are decrypted when <dir of media.kof>/TypeXmulti/txac/*.key exists."
        );
        return ExitCode::from(1);
    }
    let cmd = argv[1].as_str();
    let mut f = match File::open(&argv[2]) {
        Ok(f) => f,
        Err(e) => {
            eprintln!("{}: {e}", argv[2]);
            return ExitCode::from(1);
        }
    };
    let game = std::path::absolute(&argv[2]).ok().and_then(|p| p.parent().map(Path::to_path_buf)).unwrap_or_default();
    let have_key = load_key(&game.join("TypeXmulti/txac"));
    let dir = read_dir(&mut BufReader::new(&mut f));
    let filter = argv.get(4);
    let (mut enc, mut bad) = (0, 0);
    for e in &dir {
        if filter.is_some_and(|flt| !e.name.contains(flt.as_str())) {
            continue;
        }
        let mut buf = vec![0u8; e.size as usize];
        if f.seek(SeekFrom::Start(e.off as u64)).and_then(|_| f.read_exact(&mut buf)).is_err() {
            eprintln!("short read: {}", e.name);
            continue;
        }
        let txac = buf.starts_with(b"TXAC");
        let mut range = 0..buf.len();
        let mut decrypted = false;
        if txac {
            enc += 1;
            let (mut p, mut n): (*mut u8, usize) = (std::ptr::null_mut(), 0);
            // SAFETY: decrypts buf in place; the payload points into it
            if have_key && unsafe { x2_txac_decrypt(buf.as_mut_ptr(), buf.len(), &mut p, &mut n) } {
                let off = p as usize - buf.as_ptr() as usize;
                range = off..off + n;
                decrypted = true;
            } else {
                bad += 1;
            }
        }
        let payload = &buf[range];
        if cmd == "list" {
            let mut line = format!("{:10} {:10} {}{}", e.off, e.size, if txac { "[TXAC] " } else { "" }, e.name);
            if decrypted {
                line += "  ->";
                for b in payload.iter().take(8) {
                    line += &format!(" {b:02x}");
                }
            }
            println!("{line}");
        } else if cmd == "extract" {
            let out = Path::new(&argv[3]).join(e.name.replace('\\', "/"));
            if let Some(d) = out.parent() {
                let _ = std::fs::create_dir_all(d);
            }
            if let Err(err) = std::fs::write(&out, payload) {
                eprintln!("{}: {err}", out.display());
            }
        }
    }
    eprintln!(
        "{} entries, {enc} TXAC ({bad} not decrypted){}",
        dir.len(),
        if have_key { "" } else { ", no key found" }
    );
    ExitCode::SUCCESS
}
