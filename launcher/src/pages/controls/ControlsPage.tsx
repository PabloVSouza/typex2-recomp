import { useState } from "react";
import { useTranslation } from "react-i18next";
import { PageHeader, Row, Section, SwitchRow } from "@/components/common";
import { ControllerSetup, KeyboardEditor, PadEditor, PlayerTabs } from "@/components/controls";
import { Button, Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useAction, useAppState, useControls } from "@/hooks";
import { api } from "@/lib";
import { family, layoutOf, ownsControls, padOf, type Family } from "@/lib/data";

/** Each kind of game, with the game whose presets and actions stand for it. */
const FAMILIES: { id: Family; game: string }[] = [
  { id: "kof", game: "kof13" },
  { id: "sf4", game: "ssf4ae" },
  { id: "bb", game: "bbcs" },
];

/** Controls for every game: the player's controller, a layout per kind of game (their buttons
 *  differ) and the keyboard. A game follows them unless customized on its page; those are listed,
 *  each can follow them again. */
export function ControlsPage() {
  const { t } = useTranslation();
  const { data } = useAppState();
  const { controls, set } = useControls();
  const [fam, setFam] = useState<Family>("kof");
  const [player, setPlayer] = useState(0);
  const follow = useAction((id: string) => {
    const g = data?.games.find((x) => x.id === id);
    return g ? api.saveGameSettings(id, { ...g.settings, own_controls: false }) : Promise.resolve();
  });
  const rep = FAMILIES.find((f) => f.id === fam)!.game;
  const presets = data?.catalog.find((g) => g.id === rep)?.layouts ?? [];
  const games = (data?.games ?? []).filter((g) => g.supported);
  const titles = games.filter((g) => family(g.id) === fam).map((g) => g.title);
  const customized = games.filter((g) => ownsControls(g.settings));
  const pad = controls.pads[fam] ?? "";
  // player 2: their own layouts (pads2) or player 1's
  const pad2 = controls.own2 ? (controls.pads2[fam] ?? "") : "";
  const editing2 = player === 1 && controls.own2;
  return (
    <>
      <PageHeader kicker={t("nav.controls")} title={t("controlsPage.title")} description={t("controlsPage.description")} />
      <div className="space-y-6">
        <Section>
          <PlayerTabs player={player} onChange={setPlayer} />
          <ControllerSetup key={player} player={player} />
          {player === 1 && (
            <SwitchRow title={t("controls.same2")} description={t("controls.same2Text")} checked={!controls.own2}
              // their own layouts start from player 1's, written out (an empty one would mean the default)
              onChange={(same) => set(same ? { own2: false } : { own2: true, pads2: Object.fromEntries(FAMILIES.map((f) => [f.id, controls.pads2[f.id] || padOf(layoutOf(f.game, controls.pads[f.id] ?? ""))])) })} />
          )}
        </Section>
        <Section title={t("controlsPage.layouts")} description={t("controlsPage.layoutsText")}>
          <Tabs value={fam} onValueChange={(v) => setFam(v as Family)} className="px-5 pb-1 pt-1">
            <TabsList>
              {FAMILIES.map((f) => (
                <TabsTrigger key={f.id} value={f.id}>{t(`controlsPage.families.${f.id}`)}</TabsTrigger>
              ))}
            </TabsList>
          </Tabs>
          <div className="px-5 pb-1 text-xs text-muted-foreground">
            {titles.length ? t("controlsPage.usedBy", { games: titles.join(" · ") }) : t("controlsPage.noGames")}
          </div>
          <PadEditor key={`${player}-${fam}`} game={rep} player={player} pad={player && pad2 ? pad2 : pad} presets={presets}
            onChange={player === 1 && !editing2 ? undefined : (p) => set(player ? { pads2: { ...controls.pads2, [fam]: p } } : { pads: { ...controls.pads, [fam]: p } })} />
        </Section>
        {!data?.android && (
          <Section title={t("controls.keyboard")} description={t("controlsPage.keyboardText")}>
            <KeyboardEditor game={rep} pad={pad} pad2={pad2} keys={controls.keys} onKeys={(k) => set({ keys: k })} />
          </Section>
        )}
        <Section title={t("controlsPage.customized")} description={t("controlsPage.customizedText")}>
          {customized.length ? (
            customized.map((g) => (
              <Row key={g.id} title={g.title}>
                <Button variant="secondary" size="sm" disabled={follow.isPending} onClick={() => follow.mutate(g.id)}>
                  {t("controlsPage.followAgain")}
                </Button>
              </Row>
            ))
          ) : (
            <div className="px-5 py-3.5 text-sm text-muted-foreground">{t("controlsPage.noneCustomized")}</div>
          )}
        </Section>
      </div>
    </>
  );
}
