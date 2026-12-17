import { useState } from "react";
import { SlidersHorizontal } from "lucide-react";
import { useTranslation } from "react-i18next";
import { Row, Section, SwitchRow } from "@/components/common";
import { KeyboardEditor, PadEditor, PlayerTabs } from "@/components/controls";
import { Button, Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useAppState, useControls } from "@/hooks";
import { family, layoutOf, ownsControls, padOf } from "@/lib/data";
import type { GameEntry, GameSettings } from "@/lib";
import { useUi } from "@/stores";

/** The game's controls: the controller settings' (shown, not edited here), or its own when
 *  customized, starting from those: the controller layout and, on the desktop, the keyboard, in tabs. */
export function ControlSettings({ game, s, set }: { game: GameEntry; s: GameSettings; set: (patch: Partial<GameSettings>) => void }) {
  const { t } = useTranslation();
  // Android: played with a controller or the touch pad
  const android = !!useAppState().data?.android;
  const [tab, setTab] = useState<"pad" | "keys">("pad");
  const [player, setPlayer] = useState(0);
  const { controls, deviceOf } = useControls();
  // each player's controller, as Settings → Controllers chose it
  const deviceName = (p: number) => {
    const d = deviceOf(p);
    return d === "keyboard" ? t("controls.deviceKeyboard") : d || t(p ? "controls.deviceAuto2" : "controls.deviceAuto1");
  };
  const goSettings = useUi((u) => u.goSettings);
  const own = ownsControls(s);
  const pad = own ? s.pad : (controls.pads[family(game.id)] ?? "");
  // player 2: empty is the same layout as player 1
  const pad2 = own ? s.pad2 : controls.own2 ? (controls.pads2[family(game.id)] ?? "") : "";
  const keys = own ? s.keys : controls.keys;
  const keysTab = !android && tab === "keys";
  return (
    <Section title={t("controls.title")} description={keysTab ? t("game.keyboard.description") : t("controls.description")}>
      {!android && (
        <Tabs value={tab} onValueChange={(v) => setTab(v as "pad" | "keys")} className="px-5 pb-2 pt-1">
          <TabsList>
            <TabsTrigger value="pad">{t("controls.controller")}</TabsTrigger>
            <TabsTrigger value="keys">{t("controls.keyboard")}</TabsTrigger>
          </TabsList>
        </Tabs>
      )}
      <SwitchRow
        title={t("controls.customize")}
        description={own ? t("controls.customizeOn") : t("controls.customizeOff")}
        checked={own}
        // customizing starts from the controller settings' layout and keys
        onChange={(on) => set(on ? { own_controls: true, pad, pad2, keys } : { own_controls: false })}
      />
      <Row title={t("controls.yourControllers", { p1: deviceName(0), p2: deviceName(1) })} description={t("controls.setupText")}>
        <Button variant="secondary" size="sm" onClick={() => goSettings("controls")}>
          <SlidersHorizontal /> {t("controls.open")}
        </Button>
      </Row>
      {keysTab ? (
        <KeyboardEditor game={game.id} pad={pad} pad2={pad2} keys={keys} onKeys={own ? (k) => set({ keys: k }) : undefined} />
      ) : (
        <>
          <PlayerTabs player={player} onChange={setPlayer} />
          {player === 1 && (
            <SwitchRow title={t("controls.same2")} description={t("controls.same2Text")} checked={!pad2}
              onChange={(same) => own && set({ pad2: same ? "" : padOf(layoutOf(game.id, pad)) })} />
          )}
          <PadEditor key={player} game={game.id} player={player} pad={player && pad2 ? pad2 : pad}
            onChange={!own || (player === 1 && !pad2) ? undefined : (p) => set(player ? { pad2: p } : { pad: p })} />
        </>
      )}
    </Section>
  );
}
