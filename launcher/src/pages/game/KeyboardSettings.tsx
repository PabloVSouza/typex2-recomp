import { useEffect, useState } from "react";
import { RotateCcw } from "lucide-react";
import { useTranslation } from "react-i18next";
import { toast } from "sonner";
import { Section } from "@/components/common";
import { Button } from "@/components/ui";
import type { GameSettings } from "@/lib";
import {
  actionsFor, buttonLabel, KEY_ACTIONS, KEY_DEFAULTS, keyLabel, keymapOf, keysOf, layoutOf, RESERVED_KEYS, type KeyAction,
} from "@/lib/data";

type Slot = { player: number; action: KeyAction };

/** Both players' keys on one keyboard: click a key, then press the new one (Backspace clears it,
 *  Escape cancels). Each player's keys stand for a controller, so the buttons follow the layout above. */
export function KeyboardSettings({ game, s, set }: { game: string; s: GameSettings; set: (patch: Partial<GameSettings>) => void }) {
  const { t } = useTranslation();
  const map = keymapOf(s.keys);
  const layout = layoutOf(game, s.pad);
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
      set({ keys: keysOf(next) });
      setWaiting(null);
    };
    window.addEventListener("keydown", onKey, true);
    return () => window.removeEventListener("keydown", onKey, true);
  }, [waiting, map, set, t]);

  // a pad button's row: the button, and what it presses in this game
  const presses = (a: KeyAction) => {
    const keys = layout[a as keyof typeof layout];
    if (keys === undefined) return t(`game.keyboard.${a}` as "game.keyboard.up");
    const act = actions.find((x) => [...x.keys].sort().join("") === [...keys].sort().join(""));
    const name = act ? (act.nameKey ? t(act.nameKey) : act.name) : keys || "–";
    return `${buttonLabel(a as never)}: ${name}`;
  };

  return (
    <Section title={t("game.keyboard.title")} description={t("game.keyboard.description")}>
      <div className="divide-y divide-border/60">
        <div className="grid grid-cols-[1fr_7rem_7rem] gap-2 px-5 py-2 text-xs text-muted-foreground">
          <span />
          <span className="text-center">{t("game.keyboard.player", { n: 1 })}</span>
          <span className="text-center">{t("game.keyboard.player", { n: 2 })}</span>
        </div>
        {KEY_ACTIONS.map((a) => (
          <div key={a} className="grid grid-cols-[1fr_7rem_7rem] items-center gap-2 px-5 py-1.5">
            <span className="text-sm">{presses(a)}</span>
            {[0, 1].map((p) => {
              const isWaiting = waiting?.player === p && waiting.action === a;
              const changed = map[p][a] !== KEY_DEFAULTS[p][a];
              return (
                <Button key={p} variant={changed ? "default" : "secondary"} size="sm" className="font-mono" disabled={!!waiting && !isWaiting}
                  onClick={() => setWaiting(isWaiting ? null : { player: p, action: a })}>
                  {isWaiting ? t("game.keyboard.press") : keyLabel(map[p][a]) || "–"}
                </Button>
              );
            })}
          </div>
        ))}
        <div className="flex flex-wrap items-center justify-between gap-2 px-5 py-2.5">
          <span className="text-xs text-muted-foreground">{t("game.keyboard.fixed")}</span>
          <Button variant="secondary" size="sm" disabled={!s.keys || !!waiting} onClick={() => set({ keys: "" })}>
            <RotateCcw /> {t("controls.resetAll")}
          </Button>
        </div>
      </div>
    </Section>
  );
}
