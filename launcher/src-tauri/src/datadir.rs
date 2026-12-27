//! Where the launcher keeps its data: settings (config.json), game builds (work/), exports,
//! downloaded tools and cover art. x2-player looks for it in the same order (runtime/src/main.c):
//! 1. `X2_DATA`;
//! 2. portable: a `portable.txt` beside the app (its folder on Windows, the AppImage file's on
//!    Linux) keeps it in `data/` there;
//! 3. a folder the user chose in the launcher, named in `data-folder.txt` in the default folder;
//! 4. the default folder (the OS's app data folder).
use std::fs;
use std::path::{Path, PathBuf};

pub const POINTER: &str = "data-folder.txt";
pub const PORTABLE: &str = "portable.txt";
/// What the launcher keeps in the data folder, and nothing else: on Linux the web view's own
/// storage shares the default folder.
const ITEMS: [&str; 5] = ["config.json", "work", "exports", "tools", "art"];

pub struct Location {
    pub dir: PathBuf,
    /// "default", "chosen", "portable" or "env".
    pub kind: &'static str,
}

/// The folder holding the app as the user sees it: the AppImage file's, else the executable's.
fn app_home() -> Option<PathBuf> {
    if let Some(img) = std::env::var_os("APPIMAGE").map(PathBuf::from) {
        return img.parent().map(Path::to_path_buf);
    }
    std::env::current_exe().ok()?.parent().map(Path::to_path_buf)
}

/// Whether this copy is portable (a `portable.txt` beside the app): updates offer the portable zip.
pub fn is_portable() -> bool {
    app_home().is_some_and(|h| h.join(PORTABLE).is_file())
}

fn pointed(default: &Path) -> Option<PathBuf> {
    let text = fs::read_to_string(default.join(POINTER)).ok()?;
    let dir = PathBuf::from(text.trim());
    // a drive not plugged in: the default folder until it is back, rather than a new empty one
    (dir.is_absolute() && dir.is_dir()).then_some(dir)
}

pub fn resolve(default: &Path) -> Location {
    if let Some(dir) = std::env::var_os("X2_DATA").filter(|v| !v.is_empty()) {
        return Location { dir: dir.into(), kind: "env" };
    }
    if let Some(home) = app_home().filter(|h| h.join(PORTABLE).is_file()) {
        return Location { dir: home.join("data"), kind: "portable" };
    }
    match pointed(default) {
        Some(dir) => Location { dir, kind: "chosen" },
        None => Location { dir: default.to_path_buf(), kind: "default" },
    }
}

fn has_data(dir: &Path) -> bool {
    dir.join("config.json").is_file()
}

/// Moves the launcher's data from `current` to `target` (or, when `target` already holds a
/// launcher's data, e.g. after reinstalling the OS, switches to it and leaves `current` as it
/// is), then remembers `target`. Returns whether the data moved.
pub fn change(default: &Path, current: &Path, target: &Path) -> Result<bool, String> {
    if !target.is_absolute() {
        return Err("Choose a full folder path.".into());
    }
    fs::create_dir_all(target).map_err(|e| format!("{}: {e}", target.display()))?;
    let canon = |p: &Path| fs::canonicalize(p).unwrap_or_else(|_| p.to_path_buf());
    let (cur, tgt) = (canon(current), canon(target));
    if cur == tgt {
        return Ok(false);
    }
    let back_home = tgt == canon(default);
    if !back_home && (tgt.starts_with(&cur) || cur.starts_with(&tgt)) {
        return Err("Choose a folder outside the current data folder.".into());
    }
    let moved = if has_data(target) {
        false
    } else {
        let mine = |n: &std::ffi::OsString| ITEMS.iter().any(|i| *n == **i) || *n == *POINTER;
        let others = fs::read_dir(target).map_err(|e| e.to_string())?.flatten().any(|e| !mine(&e.file_name()) && e.file_name() != ".DS_Store");
        // the default folder may hold the web view's files (Linux)
        if others && !back_home {
            return Err("Choose an empty folder, or one that already holds the launcher's data.".into());
        }
        // CMake build folders record their own path: rebuilt in the new place
        let _ = fs::remove_dir_all(current.join("work/build"));
        for item in ITEMS {
            let from = current.join(item);
            if fs::symlink_metadata(&from).is_ok() {
                move_item(&from, &target.join(item))?;
            }
        }
        true
    };
    if back_home {
        let _ = fs::remove_file(default.join(POINTER));
    } else {
        fs::create_dir_all(default).map_err(|e| e.to_string())?;
        fs::write(default.join(POINTER), format!("{}\n", target.display())).map_err(|e| e.to_string())?;
    }
    Ok(moved)
}

fn move_item(from: &Path, to: &Path) -> Result<(), String> {
    if to.exists() {
        // a half-finished earlier move: the copy in `from` is the complete one
        let r = if to.is_dir() { fs::remove_dir_all(to) } else { fs::remove_file(to) };
        r.map_err(|e| format!("{}: {e}", to.display()))?;
    }
    if fs::rename(from, to).is_ok() {
        return Ok(());
    }
    // another drive: copy, then remove the original
    copy_tree(from, to).map_err(|e| format!("{}: {e}", to.display()))?;
    let r = if from.is_dir() { fs::remove_dir_all(from) } else { fs::remove_file(from) };
    r.map_err(|e| format!("{}: {e}", from.display()))
}

fn copy_tree(from: &Path, to: &Path) -> std::io::Result<()> {
    let meta = fs::symlink_metadata(from)?;
    if meta.file_type().is_symlink() {
        // the downloaded LLVM links its tools to each other
        #[cfg(unix)]
        return std::os::unix::fs::symlink(fs::read_link(from)?, to);
        #[cfg(not(unix))]
        return fs::copy(from, to).map(|_| ());
    }
    if meta.is_dir() {
        fs::create_dir_all(to)?;
        for e in fs::read_dir(from)? {
            let e = e?;
            copy_tree(&e.path(), &to.join(e.file_name()))?;
        }
        return Ok(());
    }
    fs::copy(from, to).map(|_| ())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn moves_switches_and_comes_back() {
        let root = std::env::temp_dir().join(format!("x2-datadir-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        let (default, a, b) = (root.join("default"), root.join("a"), root.join("b"));
        fs::create_dir_all(default.join("work/games/kof12/lib")).unwrap();
        fs::create_dir_all(default.join("work/build/mac")).unwrap();
        fs::write(default.join("config.json"), "{}").unwrap();
        fs::write(default.join("work/games/kof12/x2.env"), "X2_FPS=1\n").unwrap();
        fs::write(default.join("webview.db"), "").unwrap();
        #[cfg(unix)]
        std::os::unix::fs::symlink("x2.env", default.join("work/games/kof12/link")).unwrap();

        // into an empty folder: moved, the web view's files stay, the pointer names it
        assert!(change(&default, &default, &a).unwrap());
        assert!(a.join("work/games/kof12/x2.env").is_file());
        assert!(!a.join("work/build").exists());
        assert!(!default.join("config.json").exists() && default.join("webview.db").exists());
        assert_eq!(pointed(&default).unwrap(), a);
        #[cfg(unix)]
        assert!(copy_tree(&a.join("work"), &root.join("copy")).is_ok() && fs::read_link(root.join("copy/games/kof12/link")).is_ok());

        // a folder with other files is refused
        fs::create_dir_all(&b).unwrap();
        fs::write(b.join("game.exe"), "").unwrap();
        assert!(change(&default, &a, &b).is_err());
        // one inside the current folder too
        assert!(change(&default, &a, &a.join("sub")).is_err());

        // a folder that already holds data (a reinstalled OS): switched to, nothing moved
        fs::remove_file(b.join("game.exe")).unwrap();
        fs::write(b.join("config.json"), "{}").unwrap();
        assert!(!change(&default, &a, &b).unwrap());
        assert!(a.join("config.json").is_file());
        assert_eq!(pointed(&default).unwrap(), b);

        // back to the default folder (the web view's files there): moved, the pointer gone
        fs::write(default.join(POINTER), format!("{}\n", a.display())).unwrap();
        assert!(change(&default, &a, &default).unwrap());
        assert!(default.join("work/games/kof12/x2.env").is_file() && default.join("webview.db").exists());
        assert!(pointed(&default).is_none());
        let _ = fs::remove_dir_all(&root);
    }
}
