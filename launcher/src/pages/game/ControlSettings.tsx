import { useState } from "react";
import { useTranslation } from "react-i18next";
import { Row, Section, SelectRow } from "@/components/common";
import { Button, Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useAppState, useGamepad, type PadStyle } from "@/hooks";
import { family, layoutName, layoutOf, PAD_ARTS, padOf, STICK_PRESETS, type PadArt, type PadButton } from "@/lib/data";
import type { GameEntry, GameSettings } from "@/lib";
import { ButtonPicker } from "@/pages/game/ButtonPicker";
import { ControllerDiagram } from "@/pages/game/ControllerDiagram";
import { KeyboardEditor } from "@/pages/game/KeyboardEditor";
import { LayoutEditor } from "@/pages/game/LayoutEditor";

const CUSTOM = "__custom";

/** The controller (a layout preset; the drawing of the player's controller or arcade stick, with a
 *  picker for the button clicked on it and the game's layout for that stick; then action by action) and, on the desktop, the keyboard, in tabs. */
export function ControlSettings({ game, s, set }: { game: GameEntry; s: GameSettings; set: (patch: Partial<GameSettings>) => void }) {
  const { t } = useTranslation();
  // Android: played with a controller or the touch pad
  const android = !!useAppState().data?.android;
  const [tab, setTab] = useState<"pad" | "keys">("pad");
  const pad = useGamepad();
  const [selected, setSelected] = useState<PadButton | null>(null);
  const layout = layoutOf(game.id, s.pad);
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
          <SelectRow
            title={t("controls.art")}
            description={pad.art === "pad" ? t("controls.artText") : t("controls.stickText")}
            value={pad.art}
            options={PAD_ARTS.map((a) => ({ value: a, label: t(`controls.arts.${a}`) }))}
            onChange={(v) => pad.setArt(v as PadArt)}
          />
          {pad.art !== "pad" && (
            <Row title={t("controls.stickLayout")} description={t("controls.stickLayoutText")}>
              <Button variant="secondary" size="sm"
                onClick={() => set({ pad: padOf(layoutOf(game.id, STICK_PRESETS[family(game.id)][pad.art as Exclude<PadArt, "pad">])) })}>
                {t("controls.useStickLayout")}
              </Button>
            </Row>
          )}
          <Row
            title={pad.name ? t("controls.connected", { name: pad.name }) : t("controls.noPad")}
            description={!pad.name ? t("controls.buttonNamesText") : pad.detected === "generic" && pad.style === "auto" ? t("controls.unknownPad") : t("controls.buttonNamesDetected")}
          >
            <Tabs value={pad.style} onValueChange={(v) => pad.setStyle(v as PadStyle)}>
              <TabsList aria-label={t("controls.buttonNames")}>
                <TabsTrigger value="auto">{t("controls.auto")}</TabsTrigger>
                <TabsTrigger value="xbox">Xbox</TabsTrigger>
                <TabsTrigger value="playstation">PlayStation</TabsTrigger>
              </TabsList>
            </Tabs>
          </Row>
          <div className="px-3 py-2">
            <ControllerDiagram game={game.id} art={pad.art} layout={layout} kind={pad.kind} held={pad.held} selected={selected} onSelect={setSelected} />
          </div>
          <ButtonPicker game={game.id} layout={layout} kind={pad.kind} button={selected} onChange={(l) => set({ pad: padOf(l) })} />
          <LayoutEditor game={game.id} pad={s.pad} kind={pad.kind} onChange={(pad) => set({ pad })} />
        </>
      )}
    </Section>
  );
}
