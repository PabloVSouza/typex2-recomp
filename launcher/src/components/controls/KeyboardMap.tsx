import { useEffect, useState } from "react";
import { useTranslation } from "react-i18next";
import { RESERVED_KEYS, type KeyAction, type KeyMap } from "@/lib/data";
import { cn } from "@/lib/utils";

/** A keyboard's keys as KeyboardEvent codes, row by row, with their widths in key units; null: a
 *  gap. The main block, the navigation keys and arrows, then the number pad. */
const MAIN: [string | null, number][][] = [
  [["Escape", 1], [null, 0.5], ["F1", 1], ["F2", 1], ["F3", 1], ["F4", 1], [null, 0.5], ["F5", 1], ["F6", 1], ["F7", 1], ["F8", 1], [null, 0.5], ["F9", 1], ["F10", 1], ["F11", 1], ["F12", 1]],
  [["Backquote", 1], ["Digit1", 1], ["Digit2", 1], ["Digit3", 1], ["Digit4", 1], ["Digit5", 1], ["Digit6", 1], ["Digit7", 1], ["Digit8", 1], ["Digit9", 1], ["Digit0", 1], ["Minus", 1], ["Equal", 1], ["Backspace", 2]],
  [["Tab", 1.5], ["KeyQ", 1], ["KeyW", 1], ["KeyE", 1], ["KeyR", 1], ["KeyT", 1], ["KeyY", 1], ["KeyU", 1], ["KeyI", 1], ["KeyO", 1], ["KeyP", 1], ["BracketLeft", 1], ["BracketRight", 1], ["Backslash", 1.5]],
  [["CapsLock", 1.75], ["KeyA", 1], ["KeyS", 1], ["KeyD", 1], ["KeyF", 1], ["KeyG", 1], ["KeyH", 1], ["KeyJ", 1], ["KeyK", 1], ["KeyL", 1], ["Semicolon", 1], ["Quote", 1], ["Enter", 2.25]],
  [["ShiftLeft", 2.25], ["KeyZ", 1], ["KeyX", 1], ["KeyC", 1], ["KeyV", 1], ["KeyB", 1], ["KeyN", 1], ["KeyM", 1], ["Comma", 1], ["Period", 1], ["Slash", 1], ["ShiftRight", 2.75]],
  [["ControlLeft", 1.5], ["MetaLeft", 1.25], ["AltLeft", 1.25], ["Space", 6.25], ["AltRight", 1.25], ["MetaRight", 1.25], ["ControlRight", 1.5]],
];
const NAV: [string | null, number][][] = [
  [],
  [["Insert", 1], ["Home", 1], ["PageUp", 1]],
  [["Delete", 1], ["End", 1], ["PageDown", 1]],
  [],
  [[null, 1], ["ArrowUp", 1], [null, 1]],
  [["ArrowLeft", 1], ["ArrowDown", 1], ["ArrowRight", 1]],
];
const PAD: [string | null, number][][] = [
  [],
  [["NumLock", 1], ["NumpadDivide", 1], ["NumpadMultiply", 1], ["NumpadSubtract", 1]],
  [["Numpad7", 1], ["Numpad8", 1], ["Numpad9", 1], ["NumpadAdd", 1]],
  [["Numpad4", 1], ["Numpad5", 1], ["Numpad6", 1], [null, 1]],
  [["Numpad1", 1], ["Numpad2", 1], ["Numpad3", 1], ["NumpadEnter", 1]],
  [["Numpad0", 2], ["NumpadDecimal", 1], [null, 1]],
];
const U = 34, GAP = 4;

/** The short name printed on a key. */
function cap(code: string): string {
  const named: Record<string, string> = {
    Backquote: "`", Minus: "-", Equal: "=", BracketLeft: "[", BracketRight: "]", Backslash: "\\", Semicolon: ";", Quote: "'", Comma: ",", Period: ".",
    Slash: "/", Backspace: "⌫", Tab: "Tab", CapsLock: "Caps", Enter: "Enter", ShiftLeft: "Shift", ShiftRight: "Shift", ControlLeft: "Ctrl",
    ControlRight: "Ctrl", AltLeft: "Alt", AltRight: "Alt", MetaLeft: "⌘", MetaRight: "⌘", Space: "", Escape: "Esc", Insert: "Ins", Delete: "Del",
    Home: "Home", End: "End", PageUp: "PgUp", PageDown: "PgDn", ArrowUp: "↑", ArrowDown: "↓", ArrowLeft: "←", ArrowRight: "→", NumLock: "Num",
    NumpadDivide: "/", NumpadMultiply: "*", NumpadSubtract: "-", NumpadAdd: "+", NumpadEnter: "↵", NumpadDecimal: ".",
  };
  if (code in named) return named[code];
  return /^(?:Key|Digit|Numpad)(.+)$/.exec(code)?.[1] ?? code;
}

/** Both players' keys on a drawn keyboard: player 1's and player 2's in their colours (a key both
 *  use in a third), the keys the launcher and player keep for themselves dimmed, held keys outlined.
 *  While a key is being chosen (`choosing`), a note says taking the other player's key moves it. */
export function KeyboardMap({ map, choosing, nameOf }: { map: KeyMap; choosing: number | null; nameOf: (a: KeyAction) => string }) {
  const { t } = useTranslation();
  const [down, setDown] = useState<Set<string>>(new Set());
  useEffect(() => {
    const on = (e: KeyboardEvent) => setDown((d) => (d.has(e.code) ? d : new Set(d).add(e.code)));
    const off = (e: KeyboardEvent) => setDown((d) => { const n = new Set(d); n.delete(e.code); return n; });
    const clear = () => setDown(new Set());
    window.addEventListener("keydown", on);
    window.addEventListener("keyup", off);
    window.addEventListener("blur", clear);
    return () => {
      window.removeEventListener("keydown", on);
      window.removeEventListener("keyup", off);
      window.removeEventListener("blur", clear);
    };
  }, []);

  // who uses each key, for what
  const users = new Map<string, { player: number; action: KeyAction }[]>();
  map.forEach((p, player) =>
    (Object.entries(p) as [KeyAction, string][]).forEach(([action, code]) => code && code !== "-" && users.set(code, [...(users.get(code) ?? []), { player, action }])),
  );

  const keys: { code: string; x: number; y: number; w: number }[] = [];
  const place = (rows: [string | null, number][][], x0: number) =>
    rows.forEach((row, r) => {
      let x = x0;
      for (const [code, w] of row) {
        if (code) keys.push({ code, x, y: r * (U + GAP) + (r > 0 ? 8 : 0), w: w * U + (w - 1) * GAP });
        x += w * (U + GAP);
      }
    });
  place(MAIN, 0);
  place(NAV, 15.5 * (U + GAP));
  place(PAD, 19 * (U + GAP));
  const width = 23 * (U + GAP);
  const height = 6 * (U + GAP) + 8;

  return (
    <div className="px-5 py-2">
      <svg viewBox={`0 0 ${width} ${height}`} className="block w-full select-none font-sans" role="img" aria-label={t("controls.keyboardMap")}>
        {keys.map(({ code, x, y, w }) => {
          const who = users.get(code) ?? [];
          const p1 = who.some((u) => u.player === 0), p2 = who.some((u) => u.player === 1);
          const reserved = RESERVED_KEYS.has(code);
          const fill = p1 && p2 ? "fill-destructive/70" : p1 ? "fill-ring/80" : p2 ? "fill-primary/85" : reserved ? "fill-foreground/[0.02]" : "fill-accent";
          const used = p1 || p2;
          const title = who.map((u) => `${t("game.keyboard.player", { n: u.player + 1 })}: ${nameOf(u.action)}`).join("\n");
          return (
            <g key={code}>
              <title>{title || (reserved ? t("controls.keyReserved") : cap(code) || code)}</title>
              <rect x={x} y={y} width={w} height={U} rx={6} className={cn(fill, down.has(code) ? "stroke-foreground" : "stroke-foreground/15")}
                strokeWidth={down.has(code) ? 2 : 1} />
              <text x={x + w / 2} y={y + U / 2 + 4} textAnchor="middle"
                className={cn("text-[11px] font-semibold", used ? "fill-background" : reserved ? "fill-muted-foreground/40" : "fill-muted-foreground")}>
                {cap(code)}
              </text>
            </g>
          );
        })}
      </svg>
      <div className="mt-2 flex flex-wrap gap-x-4 gap-y-1 text-xs text-muted-foreground">
        <span className="flex items-center gap-1.5"><span className="size-3 rounded-sm bg-ring/80" /> {t("game.keyboard.player", { n: 1 })}</span>
        <span className="flex items-center gap-1.5"><span className="size-3 rounded-sm bg-primary/85" /> {t("game.keyboard.player", { n: 2 })}</span>
        <span className="flex items-center gap-1.5"><span className="size-3 rounded-sm bg-destructive/70" /> {t("controls.keyBoth")}</span>
        <span className="flex items-center gap-1.5"><span className="size-3 rounded-sm border border-foreground/15" /> {t("controls.keyReserved")}</span>
        {choosing !== null && <span className="text-destructive">{t("controls.keyMoves")}</span>}
      </div>
    </div>
  );
}
