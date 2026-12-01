//! Decryption keys some games need, fetched for the user: never stored in this project.
//!
//! Some NESiCAxLive games encrypt data files (TXAC). On a cabinet, Taito's crypto service
//! unwraps their content keys with a per-game RSA key held by the cabinet, not by the game, so
//! game dumps usually lack it. The runtime does that service's work and reads the key from
//! `<game>/TypeXmulti/txac/*.key`. When a supported game needs one and the folder has none, the
//! launcher downloads OpenParrot's public source (GPL-3.0, a pinned commit), takes the key from
//! it, checks it against the SHA-256 below and writes it into the user's game folder.
use sha2::{Digest, Sha256};
use std::fs;
use std::path::{Path, PathBuf};

type Result<T> = std::result::Result<T, String>;

const SOURCE: &str = "https://raw.githubusercontent.com/teknogods/OpenParrot/\
fc8ba632e1f67c5c340ff88f30efca743e8d38f5/OpenParrot/src/Functions/Nesica_Libs/CryptoPipe.cpp";

struct NeedsKey {
    game: &'static str,
    /// the C string variable holding the key in OpenParrot's CryptoPipe.cpp
    var: &'static str,
    /// SHA-256 of the 308-byte PRIVATEKEYBLOB
    sha256: &'static str,
}

const KEYS: &[NeedsKey] = &[NeedsKey {
    game: "p4u",
    var: "key_persona4arena",
    sha256: "c4867c5211acefb019dd74707ab6b751f517790d16738cb500039eb164874195",
}];

fn key_dir(game_dir: &Path) -> PathBuf {
    game_dir.join("TypeXmulti").join("txac")
}

fn has_key(game_dir: &Path) -> bool {
    fs::read_dir(key_dir(game_dir))
        .map(|r| r.flatten().any(|e| e.path().extension().is_some_and(|x| x.eq_ignore_ascii_case("key"))))
        .unwrap_or(false)
}

/// The key named `var` in the source: `const char *var = "<hex>";`
fn key_from_source(source: &str, var: &str) -> Option<Vec<u8>> {
    let start = source.find(&format!("{var} = \""))? + var.len() + 4;
    let hex = &source[start..start + source[start..].find('"')?];
    (0..hex.len()).step_by(2).map(|i| u8::from_str_radix(hex.get(i..i + 2)?, 16).ok()).collect()
}

/// Make sure a game that needs a key has one in its folder (`exe` is its executable).
/// Returns the file written, if any.
pub fn ensure(game_id: &str, exe: &Path) -> Result<Option<PathBuf>> {
    let Some(need) = KEYS.iter().find(|k| k.game == game_id) else { return Ok(None) };
    let dir = exe.parent().ok_or("no game folder")?;
    if has_key(dir) {
        return Ok(None);
    }
    let client = reqwest::blocking::Client::builder().user_agent("typex2-launcher").build().map_err(|e| e.to_string())?;
    let source = client
        .get(SOURCE)
        .send()
        .and_then(|r| r.error_for_status())
        .and_then(|r| r.text())
        .map_err(|e| format!("Downloading the game's decryption key: {e}"))?;
    let key = key_from_source(&source, need.var).ok_or("The decryption key was not found in OpenParrot's source.")?;
    if format!("{:x}", Sha256::digest(&key)) != need.sha256 {
        return Err("The downloaded decryption key is not the expected one.".into());
    }
    let out = key_dir(dir).join(format!("{game_id}.key"));
    fs::create_dir_all(key_dir(dir)).map_err(|e| e.to_string())?;
    fs::write(&out, &key).map_err(|e| format!("Writing {}: {e}", out.display()))?;
    Ok(Some(out))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn key_is_read_from_the_source_text() {
        let src = "const char *key_a = \"0702A0\";\nconst char *key_b = \"ff00\";";
        assert_eq!(key_from_source(src, "key_a"), Some(vec![0x07, 0x02, 0xa0]));
        assert_eq!(key_from_source(src, "key_b"), Some(vec![0xff, 0x00]));
        assert_eq!(key_from_source(src, "key_c"), None);
    }

    /// `cargo test -- --ignored`: the pinned source still holds the expected keys.
    #[test]
    #[ignore]
    fn pinned_source_has_the_keys() {
        let src = reqwest::blocking::get(SOURCE).unwrap().text().unwrap();
        for k in KEYS {
            let key = key_from_source(&src, k.var).expect(k.var);
            assert_eq!(format!("{:x}", Sha256::digest(&key)), k.sha256, "{}", k.var);
        }
        // and the whole path: a folder without a key gets one, a second call leaves it
        let dir = std::env::temp_dir().join(format!("x2-keys-{}", std::process::id()));
        fs::create_dir_all(&dir).unwrap();
        let exe = dir.join("game.exe");
        let written = ensure("p4u", &exe).unwrap().expect("a key written");
        assert_eq!(fs::read(&written).unwrap().len(), 308);
        assert_eq!(ensure("p4u", &exe).unwrap(), None);
        assert_eq!(ensure("kof12", &exe).unwrap(), None);
        fs::remove_dir_all(&dir).unwrap();
    }
}
