import { useState } from "react";
import { useTranslation } from "react-i18next";
import { Row, Section, SwitchRow } from "@/components/common";
import { ControllerSetup, KeyboardEditor, LayoutSelect, PadEditor, PlayerTabs } from "@/components/controls";
import { Button, Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useAction, useAppState, useControls } from "@/hooks";
import { api } from "@/lib";
import { artLayout, artOfLayout, family, layoutOf, ownsControls, PAD_ARTS, padOf, type Family, type PadArt } from "@/lib/data";

/** Each kind of game, with the game whose presets and actions stand for it. */
const FAMILIES: { id: Family; game: string }[] = [
  { id: "kof", game: "kof13" },
  { id: "sf4", game: "ssf4ae" },
  { id: "bb", game: "bbcs" },
];

/** Settings → Controllers: controls for every game. Per player: the layout (a controller or an
 *  arcade stick, set for every kind of game at once), then each kind of game's buttons (they
 *  differ) one by one; the keyboard. A game follows them unless customized on its page; those are
 *  listed, each can follow them again. */
export function ControlsSettings() {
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
  const games = (data?.games ?? []).filter((g) => g.supported);
  const titles = games.filter((g) => family(g.id) === fam).map((g) => g.title);
  const customized = games.filter((g) => ownsControls(g.settings));
  const pad = controls.pads[fam] ?? "";
  // player 2: their own layouts (pads2) or player 1's
  const pad2 = controls.own2 ? (controls.pads2[fam] ?? "") : "";
  const editing2 = player === 1 && controls.own2;
  const editing = player === 0 || editing2;
  // the player's layouts, per kind of game, and the one layout they all are (null: changed)
  const padsOf = (p: number) => (p ? controls.pads2 : controls.pads);
  const chosen = PAD_ARTS.find((a) => FAMILIES.every((f) => artOfLayout(f.game, padsOf(player)[f.id] ?? "") === a)) ?? null;
  const choose = (a: PadArt) => {
    const all = Object.fromEntries(FAMILIES.map((f) => [f.id, artLayout(f.game, a)]));
    set(player ? { art2: a, pads2: all } : { art: a, pads: all });
  };
  return (
    <>
      <p className="-mt-2 mb-4 text-sm text-muted-foreground">{t("controlsPage.description")}</p>
      <div className="space-y-6">
        <Section>
          <PlayerTabs player={player} onChange={setPlayer} />
          <ControllerSetup key={player} player={player} />
          {player === 1 && (
            <SwitchRow title={t("controls.same2")} description={t("controls.same2Text")} checked={!controls.own2}
              // their own layouts start from player 1's, written out (an empty one would mean the default)
              onChange={(same) => set(same ? { own2: false } : { own2: true, art2: controls.art, pads2: Object.fromEntries(FAMILIES.map((f) => [f.id, controls.pads2[f.id] || padOf(layoutOf(f.game, controls.pads[f.id] ?? ""))])) })} />
          )}
          {editing && <LayoutSelect value={chosen} onChange={choose} />}
        </Section>
        <Section title={t("controlsPage.layouts")} description={t("controlsPage.layoutsText")}>
          <Tabs value={fam} onValueChange={(v) => setFam(v as Family)} className="px-5 pb-1 pt-1">
            {/* wraps on a phone: three names do not fit in one row */}
            <TabsList className="h-auto! max-w-full flex-wrap">
              {FAMILIES.map((f) => (
                <TabsTrigger key={f.id} value={f.id}>{t(`controlsPage.families.${f.id}`)}</TabsTrigger>
              ))}
            </TabsList>
          </Tabs>
          <div className="px-5 pb-1 text-xs text-muted-foreground">
            {titles.length ? t("controlsPage.usedBy", { games: titles.join(" · ") }) : t("controlsPage.noGames")}
          </div>
          <PadEditor key={`${player}-${fam}`} game={rep} player={player} pad={player && pad2 ? pad2 : pad} chooser={false}
            onChange={!editing ? undefined : (p) => set(player ? { pads2: { ...controls.pads2, [fam]: p } } : { pads: { ...controls.pads, [fam]: p } })} />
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
