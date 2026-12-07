/** The keyboard map (X2_KEYS, runtime/src/platform_sdl.c keymap_init): each player's keys stand for a
 *  gamepad, whose buttons then press what the game's pad layout says. Keys are KeyboardEvent.code names
 *  (positions, the same on any keyboard layout). Only the entries that differ from the defaults are saved. */
import type { PadButton } from "@/lib/data/controls";

export type KeyAction = "up" | "down" | "left" | "right" | "start" | "coin" | PadButton;
export const KEY_ACTIONS: KeyAction[] = ["up", "down", "left", "right", "start", "coin", "west", "north", "r1", "l1", "south", "east", "r2", "l2", "l3", "r3"];
export type KeyMap = Record<KeyAction, string>[];

export const KEY_DEFAULTS: KeyMap = [
  { up: "KeyW", down: "KeyS", left: "KeyA", right: "KeyD", start: "Digit1", coin: "Digit5",
    west: "KeyU", north: "KeyI", r1: "KeyO", l1: "KeyP", south: "KeyJ", east: "KeyK", r2: "KeyL", l2: "Semicolon", l3: "-", r3: "-" },
  { up: "ArrowUp", down: "ArrowDown", left: "ArrowLeft", right: "ArrowRight", start: "Digit2", coin: "Digit6",
    west: "Numpad7", north: "Numpad8", r1: "Numpad9", l1: "NumpadSubtract", south: "Numpad4", east: "Numpad5", r2: "Numpad6", l2: "NumpadAdd", l3: "-", r3: "-" },
];

/** Keys the player keeps for itself (test, service, save states, capture, full screen, screenshot, quit). */
export const RESERVED_KEYS = new Set(["F1", "F2", "F5", "F7", "F9", "F10", "F11", "F12", "Escape"]);

export function keymapOf(spec: string): KeyMap {
  const map = KEY_DEFAULTS.map((p) => ({ ...p }));
  for (const tok of spec.split(/[,\s]+/)) {
    const m = /^([12])(\w+)=(\S+)$/.exec(tok);
    if (m && KEY_ACTIONS.includes(m[2] as KeyAction)) map[Number(m[1]) - 1][m[2] as KeyAction] = m[3];
  }
  return map;
}

export function keysOf(map: KeyMap): string {
  return map.flatMap((p, i) => KEY_ACTIONS.filter((a) => p[a] !== KEY_DEFAULTS[i][a]).map((a) => `${i + 1}${a}=${p[a]}`)).join(",");
}

/** A key as shown: "KeyA" -> "A", "Digit1" -> "1", "Numpad4" -> "Num 4", "ArrowUp" -> "↑". */
export function keyLabel(code: string): string {
  if (code === "-" || !code) return "";
  const arrows: Record<string, string> = { ArrowUp: "↑", ArrowDown: "↓", ArrowLeft: "←", ArrowRight: "→" };
  const signs: Record<string, string> = { Semicolon: ";", Quote: "'", Comma: ",", Period: ".", Slash: "/", Backslash: "\\", Minus: "-", Equal: "=", BracketLeft: "[", BracketRight: "]", Backquote: "`" };
  if (arrows[code]) return arrows[code];
  if (signs[code]) return signs[code];
  const m = /^(Key|Digit)(.)$/.exec(code);
  if (m) return m[2];
  const n = /^Numpad(.+)$/.exec(code);
  if (n) return `Num ${{ Add: "+", Subtract: "-", Multiply: "*", Divide: "/", Decimal: ".", Enter: "Enter" }[n[1]] ?? n[1]}`;
  return code.replace(/(Left|Right)$/, " $1");
}
