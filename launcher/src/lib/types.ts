export interface Layout { id: string; label: string; pad: string }
export interface GameInfo { id: string; title: string; board: string; year: number; publisher: string; layouts: Layout[]; resolutions: string[] }
/** touch: the on-screen touch pad, 0 automatic, 1 always, 2 never; touch_buttons: its buttons (X2_TOUCH_BUTTONS:
 *  "" the game's layout, "neogeo" A B C D in a row, or "1=a,2=c,..." slots 1-4 top row, 5-8 bottom) */
export interface GameSettings { fullscreen: boolean; fps: boolean; pad: string; pad2: string; scale: number; vsync: boolean; resolution: string; aspect: string; display_mode: string; keys: string; log_level: number; touch: number; touch_buttons: string; env: string;
  /** controls of its own (pad, keys), or the controller settings' (false); unset: its own if it has a layout or keys */
  own_controls?: boolean | null }
/** The controller settings (Settings → Controllers; config.rs Controls): each player's controller (art, art2), button names, the
 *  layout per kind of game (family: kof, sf4, bb; pads2 player 2's when own2, else the same as player
 *  1) and keyboard keys every game follows unless it has its own. */
/** device / device2: the controller each player uses, by name, or "keyboard"; "": the 1st / 2nd connected */
export interface Controls { art: string; art2: string; device: string; device2: string; names: string; pads: Record<string, string>; own2: boolean; pads2: Record<string, string>; keys: string }
export interface LibraryRecord { built: number; seconds: number; size: number; functions: number }
export interface LibraryStatus { state: "none" | "ready" | "stale"; built: LibraryRecord | null }
/** info: null for a game not supported yet (title: its folder's name) */
export interface GameEntry { id: string; path: string; title: string; supported: boolean; settings: GameSettings; info: GameInfo | null; found: boolean; library: LibraryStatus }
/** The Android app (android.rs): all-files access, the ROMs folder scanned, where packs arrive. */
export interface AndroidInfo { all_files: boolean; roms: string; incoming: string | null }
export interface Target { id: string; name: string; description: string; needs: string[] }
export interface ExportRecord { target: string; games: string[]; files: string[]; built: number }
export interface Tool { id: string; name: string; path: string | null; source: "kit" | "downloaded" | "system" | null; for_what: string; download: string | null; hint: string }
export interface Package { id: string; name: string; version: string; size: number; for_what: string }
export interface Kit { source: string; x2recomp: string | null; player: string | null; kind: "checkout" | "bundled" }
export interface AppStateData {
  version: string; os: string; arch: string; data: string; data_kind: "default" | "chosen" | "portable" | "env"; kit: Kit | null; can_play: boolean; android: AndroidInfo | null;
  catalog: GameInfo[]; games: GameEntry[]; ndk: string; jobs: number; language: string; controls: Controls; check_updates: boolean; discord: boolean; job: string | null; running: string | null;
  targets: Target[]; exports: ExportRecord[]; tools: Tool[]; packages: Package[]; tools_size: number;
}
/** A "job" event: one step of a build, download or export. */
export interface JobEvent {
  job: string;
  step: "hash" | "generate" | "compile" | "link" | "configure" | "build" | "download" | "unpack" | "done" | "error" | "cancelled";
  game?: string; tool?: string; done?: number; total?: number; message?: string; result?: unknown;
}
/** A launcher release on GitHub (updates.rs). */
/** download: the release has this system's file (else Download opens the release page). */
export interface ReleaseInfo { version: string; tag: string; newer: boolean; notes: string; download: boolean }
/** An Android device adb sees (device.rs); state "device" when usable. */
export interface Device { serial: string; model: string; state: string }
export interface DeviceList { adb: boolean; devices: Device[] }
