import { useState } from "react";
import { useTranslation } from "react-i18next";
import { Section, SelectRow } from "@/components/common";
import { Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useAppState } from "@/hooks";
import { layoutName, layoutOf, padOf } from "@/lib/data";
import type { GameEntry, GameSettings } from "@/lib";
import { KeyboardEditor } from "@/pages/game/KeyboardEditor";
import { LayoutEditor } from "@/pages/game/LayoutEditor";

const CUSTOM = "__custom";

/** The controller (a layout preset, then button by button) and, on the desktop, the keyboard, in tabs. */
export function ControlSettings({ game, s, set }: { game: GameEntry; s: GameSettings; set: (patch: Partial<GameSettings>) => void }) {
  const { t } = useTranslation();
  // Android: played with a controller or the touch pad
  const android = !!useAppState().data?.android;
  const [tab, setTab] = useState<"pad" | "keys">("pad");
  const keys = !android && tab === "keys";
  const layouts = game.info?.layouts ?? [];
  const same = (a: string, b: string) => padOf(layoutOf(game.id, a)) === padOf(layoutOf(game.id, b));
  const preset = layouts.find((l) => same(l.pad, s.pad));
  return (
    <Section title={t("controls.title")} description={keys ? t("game.keyboard.description") : t("controls.description")}>
      {!android && (
        <Tabs value={tab} onValueChange={(v) => setTab(v as "pad" | "keys")} className="px-5 pb-2 pt-1">
          <TabsList>
            <TabsTrigger value="pad">{t("controls.controller")}</TabsTrigger>
            <TabsTrigger value="keys">{t("controls.keyboard")}</TabsTrigger>
          </TabsList>
        </Tabs>
      )}
      {keys ? (
        <KeyboardEditor game={game.id} s={s} set={set} />
      ) : (
        <>
          <SelectRow
            title={t("controls.layout")}
            description={t("controls.layoutText")}
            value={preset ? preset.pad : CUSTOM}
            options={[...layouts.map((l) => ({ value: l.pad, label: layoutName(t, l) })), ...(preset ? [] : [{ value: CUSTOM, label: t("controls.custom") }])]}
            onChange={(v) => v !== CUSTOM && set({ pad: v })}
          />
          <LayoutEditor game={game.id} pad={s.pad} onChange={(pad) => set({ pad })} />
        </>
      )}
    </Section>
  );
}
