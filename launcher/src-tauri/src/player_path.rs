//! `x2-player` on the user's PATH (About → Installation → Add to PATH), so a front end or an
//! arcade cabinet starts a built game with `x2-player "<game folder>"`.
//! * macOS, Linux: a script in `~/.local/bin` that runs the app's player; on macOS, where that
//!   folder is not on PATH by default, a marked line in `~/.zprofile` adds it.
//! * Windows: the kit's `bin` folder on the user's Path.
//! * AppImage: the script runs the AppImage file with `--x2-player` (its files exist only while it
//!   runs, at a new path each time), and the launcher hands over to its own player.
//!
//! Removal undoes exactly that: the script and the line only when they carry our mark.

use std::path::Path;

#[cfg(unix)]
mod imp {
    use std::fs;
    use std::os::unix::fs::PermissionsExt;
    use std::path::{Path, PathBuf};

    const MARK: &str = "# Type X Recomp: x2-player on PATH";

    fn home() -> Result<PathBuf, String> {
        std::env::var_os("HOME").map(PathBuf::from).ok_or_else(|| "No home folder.".to_string())
    }
    fn script(home: &Path) -> PathBuf {
        home.join(".local/bin/x2-player")
    }
    fn ours(p: &Path) -> bool {
        fs::read_to_string(p).map(|t| t.contains(MARK)).unwrap_or(false)
    }
    fn quote(p: &Path) -> String {
        format!("'{}'", p.display().to_string().replace('\'', "'\\''"))
    }
    /// What the script runs: the player, or in an AppImage (mounted at a new path on every start)
    /// the AppImage file itself, which hands over to its player (`--x2-player`, crate::run_player_if_asked).
    fn target(player: &Path) -> String {
        match std::env::var_os("APPIMAGE") {
            Some(app) => format!("{} --x2-player", quote(Path::new(&app))),
            None => quote(player),
        }
    }

    pub fn added() -> bool {
        home().map(|h| ours(&script(&h))).unwrap_or(false)
    }

    pub fn add(player: &Path) -> Result<(), String> {
        let home = home()?;
        let s = script(&home);
        if s.exists() && !ours(&s) {
            return Err(format!("{} already exists and was not made by the launcher.", s.display()));
        }
        let err = |e: std::io::Error| format!("{}: {e}", s.display());
        fs::create_dir_all(s.parent().unwrap_or(&home)).map_err(err)?;
        fs::write(&s, format!("#!/bin/sh\n{MARK}\nexec {} \"$@\"\n", target(player))).map_err(err)?;
        fs::set_permissions(&s, fs::Permissions::from_mode(0o755)).map_err(err)?;
        #[cfg(target_os = "macos")]
        {
            let profile = home.join(".zprofile");
            let text = fs::read_to_string(&profile).unwrap_or_default();
            if !text.contains(MARK) {
                let sep = if text.is_empty() || text.ends_with('\n') { "" } else { "\n" };
                let line = format!("{sep}export PATH=\"$HOME/.local/bin:$PATH\" {MARK}\n");
                fs::write(&profile, text + &line).map_err(|e| format!("{}: {e}", profile.display()))?;
            }
        }
        Ok(())
    }

    pub fn remove() -> Result<(), String> {
        let home = home()?;
        let s = script(&home);
        if ours(&s) {
            fs::remove_file(&s).map_err(|e| format!("{}: {e}", s.display()))?;
        }
        #[cfg(target_os = "macos")]
        {
            let profile = home.join(".zprofile");
            if let Ok(text) = fs::read_to_string(&profile) {
                if text.contains(MARK) {
                    let kept: String = text.lines().filter(|l| !l.contains(MARK)).map(|l| format!("{l}\n")).collect();
                    fs::write(&profile, kept).map_err(|e| format!("{}: {e}", profile.display()))?;
                }
            }
        }
        Ok(())
    }
}

#[cfg(windows)]
mod imp {
    use std::os::windows::process::CommandExt;
    use std::path::Path;
    use std::process::Command;

    const KEEP: &str = "$p = [Environment]::GetEnvironmentVariable('Path', 'User'); \
        $l = @(($p -split ';') | Where-Object { $_ -and $_ -ne $env:X2_BIN })";

    /// PowerShell with the kit's bin folder in X2_BIN (no quoting of the path in the script).
    fn ps(script: &str, bin: &Path) -> Result<String, String> {
        let out = Command::new("powershell")
            .args(["-NoProfile", "-NonInteractive", "-Command", script])
            .env("X2_BIN", bin)
            .creation_flags(0x0800_0000) // CREATE_NO_WINDOW
            .output()
            .map_err(|e| format!("PowerShell: {e}"))?;
        if !out.status.success() {
            return Err(format!("PowerShell: {}", String::from_utf8_lossy(&out.stderr).trim()));
        }
        Ok(String::from_utf8_lossy(&out.stdout).trim().to_string())
    }

    fn bin_of(player: &Path) -> Result<&Path, String> {
        player.parent().ok_or_else(|| "No folder for x2-player.".to_string())
    }

    pub fn added(player: &Path) -> bool {
        let Ok(bin) = bin_of(player) else { return false };
        ps("$p = [Environment]::GetEnvironmentVariable('Path', 'User'); \
            if (($p -split ';') -contains $env:X2_BIN) { 'yes' } else { 'no' }", bin)
            .map(|s| s == "yes")
            .unwrap_or(false)
    }

    pub fn add(player: &Path) -> Result<(), String> {
        let script = format!("{KEEP}; $l += $env:X2_BIN; [Environment]::SetEnvironmentVariable('Path', ($l -join ';'), 'User')");
        ps(&script, bin_of(player)?).map(|_| ())
    }

    pub fn remove(player: &Path) -> Result<(), String> {
        let script = format!("{KEEP}; [Environment]::SetEnvironmentVariable('Path', ($l -join ';'), 'User')");
        ps(&script, bin_of(player)?).map(|_| ())
    }
}

/// Whether x2-player is on PATH through this launcher.
pub fn added(player: &Path) -> bool {
    #[cfg(unix)]
    {
        let _ = player;
        imp::added()
    }
    #[cfg(windows)]
    return imp::added(player);
}

pub fn set(player: &Path, add: bool) -> Result<(), String> {
    #[cfg(unix)]
    return if add { imp::add(player) } else { imp::remove() };
    #[cfg(windows)]
    return if add { imp::add(player) } else { imp::remove(player) };
}

/// At start: the script follows the app if it moved (Unix; Windows keeps the folder it added).
pub fn refresh(player: &Path) {
    #[cfg(unix)]
    if imp::added() {
        let _ = imp::add(player);
    }
    #[cfg(windows)]
    let _ = player;
}

#[cfg(all(test, unix))]
mod tests {
    use std::fs;

    #[test]
    fn add_and_remove_keep_the_users_files() {
        let home = std::env::temp_dir().join(format!("x2 path's test {}", std::process::id()));
        let _ = fs::remove_dir_all(&home);
        fs::create_dir_all(&home).unwrap();
        fs::write(home.join(".zprofile"), "export EDITOR=vim").unwrap();
        // a player path with a space and a quote, as an app folder may have
        let player = home.join("Type X's app/x2-player");
        fs::create_dir_all(player.parent().unwrap()).unwrap();
        fs::write(&player, "#!/bin/sh\necho \"ran $*\"\n").unwrap();
        fs::set_permissions(&player, std::os::unix::fs::PermissionsExt::from_mode(0o755)).unwrap();
        let old_home = std::env::var_os("HOME");
        std::env::set_var("HOME", &home);
        std::env::remove_var("APPIMAGE");

        assert!(!super::added(&player));
        super::set(&player, true).unwrap();
        assert!(super::added(&player));
        let out = std::process::Command::new(home.join(".local/bin/x2-player")).args(["a b", "c"]).output().unwrap();
        assert_eq!(String::from_utf8_lossy(&out.stdout), "ran a b c\n");
        if cfg!(target_os = "macos") {
            let p = fs::read_to_string(home.join(".zprofile")).unwrap();
            assert!(p.starts_with("export EDITOR=vim\nexport PATH=\"$HOME/.local/bin:$PATH\""), "{p}");
        }
        super::set(&player, true).unwrap(); // twice: one line only
        if cfg!(target_os = "macos") {
            assert_eq!(fs::read_to_string(home.join(".zprofile")).unwrap().matches(".local/bin").count(), 1);
        }

        super::set(&player, false).unwrap();
        assert!(!super::added(&player));
        assert!(!home.join(".local/bin/x2-player").exists());
        assert_eq!(fs::read_to_string(home.join(".zprofile")).unwrap(), "export EDITOR=vim\n");

        // a script that is not ours is left alone
        fs::write(home.join(".local/bin/x2-player"), "#!/bin/sh\n").unwrap();
        assert!(super::set(&player, true).is_err());
        super::set(&player, false).unwrap();
        assert!(home.join(".local/bin/x2-player").exists());
        if let Some(h) = old_home {
            std::env::set_var("HOME", h);
        }
        fs::remove_dir_all(&home).unwrap();
    }
}
