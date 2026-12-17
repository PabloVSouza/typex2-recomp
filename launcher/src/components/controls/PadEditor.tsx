import { useState } from "react";
import { useTranslation } from "react-i18next";
import { Row, SelectRow } from "@/components/common";
import { ButtonPicker } from "@/components/controls/ButtonPicker";
import { ControllerDiagram } from "@/components/controls/ControllerDiagram";
import { LayoutEditor } from "@/components/controls/LayoutEditor";
import { Button } from "@/components/ui";
import { useControls, useGamepad } from "@/hooks";
import type { Layout as Preset } from "@/lib";
import { family, layoutName, layoutOf, padOf, STICK_PRESETS, type PadArt, type PadButton } from "@/lib/data";

const CUSTOM = "__custom";

/** One game's (or one kind of game's) controller layout for a player (0 or 1): presets, the layout
 *  for the player's stick, the drawing of their controller with a picker for the button clicked on
 *  it, then action by action. Without onChange only the drawing, to show the layout. */
export function PadEditor({ game, player = 0, pad, presets, onChange }: {
  game: string; player?: number; pad: string; presets: Preset[]; onChange?: (pad: string) => void;
}) {
  const { t } = useTranslation();
  const gamepad = useGamepad(player);
  const { artOf, kindOf } = useControls();
  const art = artOf(player);
  const kind = kindOf(gamepad.detected);
  const [selected, setSelected] = useState<PadButton | null>(null);
  const layout = layoutOf(game, pad);
  const same = (a: string, b: string) => padOf(layoutOf(game, a)) === padOf(layoutOf(game, b));
  const preset = presets.find((l) => same(l.pad, pad));

  const drawing = (
    <div className="px-3 py-2">
      <ControllerDiagram game={game} art={art} layout={layout} kind={kind} held={gamepad.held} selected={onChange ? selected : null}
        onSelect={onChange ? setSelected : () => {}} />
    </div>
  );
  if (!onChange) return drawing;
  return (
    <>
      <SelectRow
        title={t("controls.layout")}
        description={t("controls.layoutText")}
        value={preset ? preset.pad : CUSTOM}
        options={[...presets.map((l) => ({ value: l.pad, label: layoutName(t, l) })), ...(preset ? [] : [{ value: CUSTOM, label: t("controls.custom") }])]}
        onChange={(v) => v !== CUSTOM && onChange(v)}
      />
      {art !== "pad" && (
        <Row title={t("controls.stickLayout")} description={t("controls.stickLayoutText")}>
          <Button variant="secondary" size="sm" onClick={() => onChange(padOf(layoutOf(game, STICK_PRESETS[family(game)][art as Exclude<PadArt, "pad">])))}>
            {t("controls.useStickLayout")}
          </Button>
        </Row>
      )}
      {drawing}
      <ButtonPicker game={game} layout={layout} kind={kind} button={selected} onChange={(l) => onChange(padOf(l))} />
      <LayoutEditor game={game} pad={pad} kind={kind} onChange={onChange} />
    </>
  );
}
