import { useTranslation } from "react-i18next";
import { Row, SelectRow } from "@/components/common";
import { Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useControls, useGamepad } from "@/hooks";
import { PAD_ARTS, type PadArt } from "@/lib/data";

/** A player's controller (0 or 1), for every game: what to draw (a controller or an arcade stick
 *  layout), and the button names (as the connected controller says, or chosen; for both players). */
export function ControllerSetup({ player = 0 }: { player?: number }) {
  const { t } = useTranslation();
  const pad = useGamepad(player);
  const { artOf, names, set } = useControls();
  const art = artOf(player);
  return (
    <>
      <SelectRow
        title={t("controls.art")}
        description={art === "pad" ? t("controls.artText") : t("controls.stickText")}
        value={art}
        options={PAD_ARTS.map((a) => ({ value: a, label: t(`controls.arts.${a}`) }))}
        onChange={(v) => set(player ? { art2: v as PadArt } : { art: v as PadArt })}
      />
      <Row
        title={pad.name ? t("controls.connected", { name: pad.name }) : t("controls.noPad")}
        description={!pad.name ? t("controls.buttonNamesText") : pad.detected === "generic" && names === "auto" ? t("controls.unknownPad") : t("controls.buttonNamesDetected")}
      >
        <Tabs value={names} onValueChange={(v) => set({ names: v === "auto" ? "" : String(v) })}>
          <TabsList aria-label={t("controls.buttonNames")}>
            <TabsTrigger value="auto">{t("controls.auto")}</TabsTrigger>
            <TabsTrigger value="xbox">Xbox</TabsTrigger>
            <TabsTrigger value="playstation">PlayStation</TabsTrigger>
          </TabsList>
        </Tabs>
      </Row>
    </>
  );
}
