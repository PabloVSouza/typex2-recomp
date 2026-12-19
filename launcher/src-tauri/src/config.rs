//! The launcher's settings: the user's game folders with their per-game options, and where
//! builds go. One JSON file in the app's data folder.
use serde::{Deserialize, Serialize};
use std::collections::BTreeMap;
use std::fs;
use std::path::{Path, PathBuf};

#[derive(Serialize, Deserialize, Clone, Default)]
#[serde(default)]
pub struct GameSettings {
    pub fullscreen: bool,
    /// FPS overlay at start (X2_FPS=1).
    pub fps: bool,
    /// X2_PAD line; empty = the game's default layout.
    pub pad: String,
    /// X2_PAD2, player 2's layout; empty = the same as player 1's.
    pub pad2: String,
    /// X2_KEYS: the keyboard entries that differ from the defaults ("1west=KeyQ,2start=Digit2").
    pub keys: String,
    /// Backbuffer scale (X2_BB_SCALE); 0 = automatic.
    pub scale: u32,
    /// Vsynced presentation (X2_VSYNC=1).
    pub vsync: bool,
    /// The game's resolution (X2_HD): "" its default, "hd" or "sd" (640x480) for games with both.
    pub resolution: String,
    /// The picture's shape (X2_ASPECT): "" the game's own, "stretch", "4:3" or "16:9".
    pub aspect: String,
    /// Full screen in this display mode, "WxH" (X2_DISPLAY_MODE); "" the desktop's.
    pub display_mode: String,
    /// Log level 0-3 (-v, -vv, -vvv).
    pub log_level: u8,
    /// On-screen touch pad: 0 automatic (touch screens without a pad), 1 always, 2 never (X2_TOUCH).
    pub touch: u8,
    /// The touch pad's buttons (X2_TOUCH_BUTTONS): "" the game's layout (punches over kicks), "neogeo"
    /// A B C D in a row, or a custom list "1=a,2=c,5=b,..." (slots 1-4 the top row, 5-8 the bottom).
    pub touch_buttons: String,
    /// Extra environment, one KEY=VALUE per line.
    pub env: String,
    /// Controls of its own (pad and keys above) or the controller settings (Settings → Controllers)'s (false). Unset in settings
    /// saved before there was a controller settings (Settings → Controllers): a layout or keys already set mean its own.
    pub own_controls: Option<bool>,
    /// Each player's controller (X2_PLAYER1 / X2_PLAYER2), from the controller settings: not saved
    /// per game, filled in by resolved().
    #[serde(skip)]
    pub players: [String; 2],
    /// Discord Rich Presence off (X2_DISCORD=0), from the launcher's settings: not saved per game,
    /// filled in by Config::settings().
    #[serde(skip)]
    pub no_discord: bool,
}

/// The controller settings (Settings → Controllers): the player's controller and the layouts every game follows unless it has
/// controls of its own (GameSettings::own_controls).
#[derive(Serialize, Deserialize, Clone, Default, PartialEq)]
#[serde(default)]
pub struct Controls {
    /// How the launcher draws player 1's controller: "pad", or an arcade stick ("stick4", "stick33",
    /// "stick44", "stick44l"); art2 player 2's.
    pub art: String,
    pub art2: String,
    /// The controller each player uses, by name (as x2-player --list-pads gives it), or "keyboard";
    /// "": the first and second connected (X2_PLAYER1 / X2_PLAYER2).
    pub device: String,
    pub device2: String,
    /// Button names: "" as the controller says (Gamepad API), "xbox" or "playstation".
    pub names: String,
    /// X2_PAD per kind of game (games::family: "kof", "sf4", "bb"); none or empty: the game's default.
    pub pads: BTreeMap<String, String>,
    /// Player 2 with layouts of their own (pads2, as X2_PAD2); false: the same as player 1.
    pub own2: bool,
    pub pads2: BTreeMap<String, String>,
    /// X2_KEYS for every game.
    pub keys: String,
}

/// First line of an x2.env whose X2_PAD / X2_KEYS come from the controller settings (Settings → Controllers): reading it back
/// keeps the game following them (no "=" in it, so it is never a setting).
pub const FROM_CONTROLS: &str = "# x2: X2_PAD, X2_PAD2 and X2_KEYS come from the launcher's controller settings; delete this line to keep them for this game";

#[derive(Serialize, Deserialize, Clone)]
pub struct GameEntry {
    pub id: String,
    pub path: String,
    #[serde(default)]
    pub settings: GameSettings,
}

#[derive(Serialize, Deserialize, Clone, Default)]
#[serde(default)]
pub struct Config {
    pub games: Vec<GameEntry>,
    /// Android NDK folder, when not found by itself.
    pub ndk: String,
    /// Build jobs; 0 = all cores but two.
    pub jobs: u32,
    /// No automatic check for new releases (on by default).
    pub no_update_check: bool,
    /// No Discord Rich Presence (the game on the player's Discord profile; on by default).
    pub no_discord: bool,
    /// The launcher's language ("" = the system's).
    pub language: String,
    pub controls: Controls,
}

impl Config {
    pub fn load(path: &Path) -> Config {
        fs::read_to_string(path).ok().and_then(|t| serde_json::from_str(&t).ok()).unwrap_or_default()
    }

    /// Written to a temporary file and renamed, so a crash never leaves half a file.
    pub fn save(&self, path: &Path) -> Result<(), String> {
        if let Some(dir) = path.parent() {
            fs::create_dir_all(dir).map_err(|e| e.to_string())?;
        }
        let tmp = path.with_extension("json.tmp");
        fs::write(&tmp, serde_json::to_vec_pretty(self).map_err(|e| e.to_string())?).map_err(|e| e.to_string())?;
        fs::rename(&tmp, path).map_err(|e| e.to_string())
    }

    pub fn game(&self, id: &str) -> Option<&GameEntry> {
        self.games.iter().find(|g| g.id == id)
    }

    /// The settings a game runs with: its own, the controller settings' (GameSettings::resolved) and
    /// the launcher-wide ones.
    pub fn settings(&self, g: &GameEntry) -> GameSettings {
        let mut s = g.settings.resolved(&g.id, &self.controls);
        s.no_discord = self.no_discord;
        s
    }

    pub fn ndk_setting(&self) -> Option<&str> {
        Some(self.ndk.as_str()).filter(|s| !s.is_empty())
    }

    pub fn jobs(&self) -> usize {
        if self.jobs > 0 {
            return self.jobs as usize;
        }
        std::thread::available_parallelism().map(|n| n.get().saturating_sub(2).max(1)).unwrap_or(4)
    }
}

impl GameSettings {
    pub fn owns_controls(&self) -> bool {
        self.own_controls.unwrap_or(!self.pad.trim().is_empty() || !self.pad2.trim().is_empty() || !self.keys.trim().is_empty())
    }

    /// The settings the game runs with: its own controls, or the controller settings (Settings → Controllers)'s layout for its
    /// kind of game and keys.
    pub fn resolved(&self, id: &str, c: &Controls) -> GameSettings {
        let mut s = self.clone();
        // the controllers are the player's, whatever the game's layout
        s.players = [c.device.clone(), c.device2.clone()];
        if !self.owns_controls() {
            s.pad = c.pads.get(crate::games::family(id)).cloned().unwrap_or_default();
            s.pad2 = if c.own2 { c.pads2.get(crate::games::family(id)).cloned().unwrap_or_default() } else { String::new() };
            s.keys = c.keys.clone();
            s.own_controls = Some(false);
        }
        s
    }

    /// The environment and arguments the runtime reads (README, "Debugging switches").
    pub fn launch(&self) -> (Vec<(String, String)>, Vec<String>) {
        let mut env = Vec::new();
        let mut args = Vec::new();
        if self.fps {
            env.push(("X2_FPS".into(), "1".into()));
        }
        if !self.pad.trim().is_empty() {
            env.push(("X2_PAD".into(), self.pad.trim().into()));
        }
        if !self.pad2.trim().is_empty() {
            env.push(("X2_PAD2".into(), self.pad2.trim().into()));
        }
        for (i, p) in self.players.iter().enumerate() {
            if !p.trim().is_empty() {
                env.push((format!("X2_PLAYER{}", i + 1), p.trim().into()));
            }
        }
        if !self.keys.trim().is_empty() {
            env.push(("X2_KEYS".into(), self.keys.trim().into()));
        }
        if self.scale > 0 {
            env.push(("X2_BB_SCALE".into(), self.scale.to_string()));
        }
        if self.vsync {
            env.push(("X2_VSYNC".into(), "1".into()));
        }
        match self.resolution.as_str() {
            "hd" => env.push(("X2_HD".into(), "1".into())),
            "sd" => env.push(("X2_HD".into(), "0".into())),
            _ => {}
        }
        if !self.aspect.is_empty() {
            env.push(("X2_ASPECT".into(), self.aspect.clone()));
        }
        if !self.display_mode.is_empty() {
            env.push(("X2_DISPLAY_MODE".into(), self.display_mode.clone()));
        }
        match self.touch {
            1 => env.push(("X2_TOUCH".into(), "1".into())),
            2 => env.push(("X2_TOUCH".into(), "0".into())),
            _ => {}
        }
        if !self.touch_buttons.trim().is_empty() {
            env.push(("X2_TOUCH_BUTTONS".into(), self.touch_buttons.trim().into()));
        }
        if self.no_discord {
            env.push(("X2_DISCORD".into(), "0".into()));
        }
        for line in self.env.lines().map(str::trim).filter(|l| !l.is_empty() && !l.starts_with('#')) {
            if let Some((k, v)) = line.split_once('=') {
                env.push((k.trim().into(), v.trim().into()));
            }
        }
        if self.fullscreen {
            args.push("-f".into());
        }
        if self.log_level > 0 {
            args.push(format!("-{}", "v".repeat(self.log_level.min(3) as usize)));
        }
        (env, args)
    }
}

impl GameSettings {
    /// The game folder's `x2.env` for these settings (Android: the app and ES-DE launches read it).
    /// The log level, an argument on the desktop, is X2_LOG there.
    pub fn env_file(&self) -> String {
        let mut env = self.launch().0;
        if self.log_level > 0 {
            env.insert(0, ("X2_LOG".into(), self.log_level.min(3).to_string()));
        }
        let from_controls = self.own_controls == Some(false)
            && (!self.pad.trim().is_empty() || !self.pad2.trim().is_empty() || !self.keys.trim().is_empty());
        let head = if from_controls { format!("{FROM_CONTROLS}\n") } else { String::new() };
        head + &env.iter().map(|(k, v)| format!("{k}={v}\n")).collect::<String>()
    }

    /// The desktop copy x2-player reads when started without the launcher (`work/games/<id>/x2.env`):
    /// the game folder's `x2.env` lines plus full screen, an argument when the launcher starts it.
    pub fn player_env(&self) -> String {
        let mut text = self.env_file();
        if self.fullscreen {
            text.push_str("X2_FULLSCREEN=1\n");
        }
        text
    }

    /// Settings from an existing `x2.env`: the switches the launcher shows become its settings,
    /// every other line stays in the extra environment.
    pub fn from_env_file(text: &str) -> GameSettings {
        let mut s = GameSettings::default();
        let mut extra = Vec::new();
        for line in text.lines().map(str::trim).filter(|l| !l.is_empty()) {
            if line == FROM_CONTROLS {
                s.own_controls = Some(false);
                continue;
            }
            let Some((k, v)) = line.split_once('=').map(|(k, v)| (k.trim(), v.trim())) else {
                extra.push(line);
                continue;
            };
            match k {
                "X2_FPS" => s.fps = v != "0",
                "X2_PAD" => s.pad = v.into(),
                "X2_PAD2" => s.pad2 = v.into(),
                "X2_PLAYER1" => s.players[0] = v.into(),
                "X2_PLAYER2" => s.players[1] = v.into(),
                "X2_KEYS" => s.keys = v.into(),
                "X2_BB_SCALE" => s.scale = v.parse().unwrap_or(0),
                "X2_VSYNC" => s.vsync = v != "0",
                "X2_HD" => s.resolution = if v == "0" { "sd" } else { "hd" }.into(),
                "X2_ASPECT" => s.aspect = v.into(),
                "X2_DISPLAY_MODE" => s.display_mode = v.into(),
                "X2_TOUCH" => s.touch = if v == "0" { 2 } else { 1 },
                "X2_TOUCH_BUTTONS" => s.touch_buttons = v.into(),
                "X2_LOG" => s.log_level = v.parse::<u8>().unwrap_or(0).min(3),
                _ => extra.push(line),
            }
        }
        s.env = extra.join("\n");
        s
    }
}

pub fn path(data: &Path) -> PathBuf {
    data.join("config.json")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn settings_become_runtime_switches() {
        let s = GameSettings { fps: true, pad: " l1=1 ".into(), scale: 2, fullscreen: true, log_level: 2, env: "# note\nX2_TOUCH=0\nbad line\n".into(), ..Default::default() };
        let (env, args) = s.launch();
        assert_eq!(env, vec![("X2_FPS".into(), "1".into()), ("X2_PAD".into(), "l1=1".into()), ("X2_BB_SCALE".into(), "2".into()), ("X2_TOUCH".into(), "0".into())]);
        assert_eq!(args, vec!["-f".to_string(), "-vv".to_string()]);
        assert!(GameSettings::default().launch().0.is_empty());
    }

    #[test]
    fn env_files_round_trip_through_settings() {
        let text = "X2_LOG=2\nX2_FPS=1\nX2_PAD=l1=a,west=c\nX2_HD=0\nX2_ASPECT=4:3\n# mine\nX2_TOUCH=0\nX2_TOUCH_BUTTONS=neogeo\nX2_PACELOG=1\n";
        let s = GameSettings::from_env_file(text);
        assert!(s.fps);
        assert_eq!(s.resolution, "sd");
        assert_eq!(s.aspect, "4:3");
        assert_eq!(s.pad, "l1=a,west=c");
        assert_eq!(s.touch, 2);
        assert_eq!(s.touch_buttons, "neogeo");
        assert_eq!(s.env, "# mine\nX2_PACELOG=1");
        assert_eq!(s.log_level, 2);
        assert_eq!(s.env_file(), "X2_LOG=2\nX2_FPS=1\nX2_PAD=l1=a,west=c\nX2_HD=0\nX2_ASPECT=4:3\nX2_TOUCH=0\nX2_TOUCH_BUTTONS=neogeo\nX2_PACELOG=1\n");
        assert_eq!(GameSettings::default().env_file(), "");
    }

    #[test]
    fn games_follow_the_controllers_page_unless_they_have_their_own() {
        let mut c = Controls::default();
        c.pads.insert("kof".into(), "r1=f".into());
        c.keys = "1west=KeyQ".into();
        // an old setting with a layout keeps it; one without follows the page
        let own = GameSettings { pad: "l1=e".into(), ..Default::default() };
        assert_eq!(own.resolved("kof13", &c).pad, "l1=e");
        let follows = GameSettings::default().resolved("kof13", &c);
        assert_eq!((follows.pad.as_str(), follows.keys.as_str()), ("r1=f", "1west=KeyQ"));
        assert_eq!(GameSettings::default().resolved("ssf4ae", &c).pad, "");
        // player 2: the same as player 1 unless the page gives them their own
        c.pads2.insert("kof".into(), "l1=a".into());
        assert_eq!(GameSettings::default().resolved("kof13", &c).pad2, "");
        c.own2 = true;
        assert_eq!(GameSettings::default().resolved("kof13", &c).pad2, "l1=a");
        assert!(GameSettings::default().resolved("kof13", &c).env_file().contains("X2_PAD2=l1=a\n"));
        c.own2 = false;
        // the controllers chosen go to every game, its own layout or not
        c.device2 = "keyboard".into();
        assert!(own.resolved("kof13", &c).env_file().contains("X2_PLAYER2=keyboard\n"));
        assert!(!own.resolved("kof13", &c).env_file().contains("X2_PLAYER1"));
        let cfg = Config { no_discord: true, games: vec![GameEntry { id: "kof13".into(), path: String::new(), settings: GameSettings::default() }], ..Default::default() };
        assert!(cfg.settings(&cfg.games[0]).player_env().contains("X2_DISCORD=0\n"));
        // its x2.env says so, and reads back as following
        let text = follows.env_file();
        assert!(text.starts_with(FROM_CONTROLS));
        let back = GameSettings::from_env_file(&text);
        assert_eq!(back.own_controls, Some(false));
        assert!(!back.env.contains("x2:"));
        // turned to its own, the stored layout is used again
        let mine = GameSettings { pad: "l1=e".into(), own_controls: Some(true), ..Default::default() };
        assert_eq!(mine.resolved("kof13", &c).pad, "l1=e");
        assert!(!mine.resolved("kof13", &c).env_file().contains("x2:"));
    }

    #[test]
    fn player_env_adds_full_screen() {
        let s = GameSettings { fullscreen: true, aspect: "4:3".into(), ..Default::default() };
        assert_eq!(s.player_env(), "X2_ASPECT=4:3\nX2_FULLSCREEN=1\n");
        assert_eq!(GameSettings::default().player_env(), "");
    }

    #[test]
    fn config_round_trips_and_tolerates_missing_fields() {
        let dir = std::env::temp_dir().join(format!("x2-config-{}", std::process::id()));
        let p = path(&dir);
        assert!(Config::load(&p).games.is_empty());
        let mut c = Config::default();
        c.games.push(GameEntry { id: "kof12".into(), path: "/games/kof12".into(), settings: Default::default() });
        c.save(&p).unwrap();
        assert_eq!(Config::load(&p).game("kof12").unwrap().path, "/games/kof12");
        fs::write(&p, r#"{"games":[{"id":"bbcs","path":"x"}]}"#).unwrap();
        assert!(!Config::load(&p).game("bbcs").unwrap().settings.fps);
        fs::remove_dir_all(&dir).unwrap();
    }
}
