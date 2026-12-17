import { useEffect, useState } from "react";
import { RotateCcw } from "lucide-react";
import { useTranslation } from "react-i18next";
import { toast } from "sonner";
import { KeyboardMap } from "@/components/controls/KeyboardMap";
import { Button } from "@/components/ui";
import {
  actionsFor, buttonLabel, KEY_ACTIONS, KEY_DEFAULTS, keyLabel, keymapOf, keysOf, layoutOf, RESERVED_KEYS, type KeyAction,
} from "@/lib/data";

type Slot = { player: number; action: KeyAction };

/** Both players' keys on one keyboard: click a key, then press the new one (Backspace clears it,
 *  Escape cancels). Each player's keys stand for their controller, so the buttons follow their
 *  layout: `pad`, and `pad2` for player 2 (empty: the same). Without onKeys it only shows them. */
export function KeyboardEditor({ game, pad, pad2 = "", keys, onKeys }: {
  game: string; pad: string; pad2?: string; keys: string; onKeys?: (keys: string) => void;
}) {
  const { t } = useTranslation();
  const map = keymapOf(keys);
  const layouts = [layoutOf(game, pad), layoutOf(game, pad2 || pad)];
  const actions = actionsFor(game);
  const [waiting, setWaiting] = useState<Slot | null>(null);

  useEffect(() => {
    if (!waiting) return;
    // capture phase, so the launcher's own arrow-key navigation never sees the key
    const onKey = (e: KeyboardEvent) => {
      e.preventDefault();
      e.stopImmediatePropagation();
      if (e.code === "Escape") return setWaiting(null);
      if (RESERVED_KEYS.has(e.code)) {
        toast.error(t("game.keyboard.reserved", { key: e.code }));
        return;
      }
      const next = map.map((p) => ({ ...p }));
      const code = e.code === "Backspace" || e.code === "Delete" ? "-" : e.code;
      // a key does one thing: free it wherever else it was
      if (code !== "-") next.forEach((p) => KEY_ACTIONS.forEach((a) => p[a] === code && (p[a] = "-")));
      next[waiting.player][waiting.action] = code;
      onKeys?.(keysOf(next));
      setWaiting(null);
    };
    window.addEventListener("keydown", onKey, true);
    return () => window.removeEventListener("keydown", onKey, true);
  }, [waiting, map, onKeys, t]);

  // a row: a direction, Start or Coin, or a pad button (what it presses differs per player)
  const isButton = (a: KeyAction) => layouts[0][a as keyof (typeof layouts)[0]] !== undefined;
  const rowName = (a: KeyAction) => (isButton(a) ? buttonLabel(a as never) : t(`game.keyboard.${a}` as "game.keyboard.up"));
  const presses = (a: KeyAction, player: number) => {
    const pressed = layouts[player][a as keyof (typeof layouts)[0]] ?? "";
    const act = actions.find((x) => [...x.keys].sort().join("") === [...pressed].sort().join(""));
    return act ? (act.nameKey ? t(act.nameKey) : (act.name ?? pressed)) : pressed.toUpperCase() || "–";
  };

  return (
    <>
      <KeyboardMap map={map} choosing={waiting?.player ?? null} nameOf={rowName} />
      <div className="divide-y divide-border/60">
        <div className="grid grid-cols-[1fr_7rem_7rem] gap-2 px-5 py-2 text-xs text-muted-foreground">
          <span />
          <span className="text-center">{t("game.keyboard.player", { n: 1 })}</span>
          <span className="text-center">{t("game.keyboard.player", { n: 2 })}</span>
        </div>
        {KEY_ACTIONS.map((a) => (
          <div key={a} className="grid grid-cols-[1fr_7rem_7rem] items-center gap-2 px-5 py-1.5">
            <span className="text-sm">{rowName(a)}</span>
            {[0, 1].map((p) => {
              const isWaiting = waiting?.player === p && waiting.action === a;
              const changed = map[p][a] !== KEY_DEFAULTS[p][a];
              return (
                <div key={p} className="flex min-w-0 flex-col items-stretch gap-0.5">
                  <Button variant={changed ? "default" : "secondary"} size="sm" className="font-mono" disabled={!onKeys || (!!waiting && !isWaiting)}
                    onClick={() => setWaiting(isWaiting ? null : { player: p, action: a })}>
                    {isWaiting ? t("game.keyboard.press") : keyLabel(map[p][a]) || "–"}
                  </Button>
                  {isButton(a) && <span className="truncate text-center text-[11px] text-muted-foreground">{presses(a, p)}</span>}
                </div>
              );
            })}
          </div>
        ))}
        {onKeys && (
          <div className="flex flex-wrap items-center justify-between gap-2 px-5 py-2.5">
            <span className="text-xs text-muted-foreground">{t("game.keyboard.fixed")}</span>
            <Button variant="secondary" size="sm" disabled={!keys || !!waiting} onClick={() => onKeys("")}>
              <RotateCcw /> {t("controls.resetAll")}
            </Button>
          </div>
        )}
      </div>
    </>
  );
}
