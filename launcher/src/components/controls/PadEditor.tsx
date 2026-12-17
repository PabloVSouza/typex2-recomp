import { useState } from "react";
import { ButtonPicker } from "@/components/controls/ButtonPicker";
import { ControllerDiagram } from "@/components/controls/ControllerDiagram";
import { LayoutEditor } from "@/components/controls/LayoutEditor";
import { LayoutSelect } from "@/components/controls/LayoutSelect";
import { useControls, useGamepad } from "@/hooks";
import { artLayout, artOfLayout, layoutOf, padOf, type PadButton } from "@/lib/data";

/** One game's (or one kind of game's) controller layout for a player (0 or 1): the layout (a
 *  controller or an arcade stick; unless `chooser` is off, as on the page that picks it for every
 *  kind of game), the drawing of it with a picker for the button clicked on it, then action by
 *  action. The drawing is of the layout chosen, or of the player's last one once changed button by
 *  button. Without onChange only the drawing, to show the layout. */
export function PadEditor({ game, player = 0, pad, chooser = true, onChange }: {
  game: string; player?: number; pad: string; chooser?: boolean; onChange?: (pad: string) => void;
}) {
  const gamepad = useGamepad(player);
  const { artOf, kindOf } = useControls();
  const kind = kindOf(gamepad.detected);
  const [selected, setSelected] = useState<PadButton | null>(null);
  const layout = layoutOf(game, pad);
  const current = artOfLayout(game, pad);
  const art = current ?? artOf(player);

  const drawing = (
    <div className="px-3 py-2">
      <ControllerDiagram game={game} art={art} layout={layout} kind={kind} held={gamepad.held} selected={onChange ? selected : null}
        onSelect={onChange ? setSelected : () => {}} />
    </div>
  );
  if (!onChange) return drawing;
  return (
    <>
      {chooser && <LayoutSelect value={current} onChange={(a) => onChange(artLayout(game, a))} />}
      {drawing}
      <ButtonPicker game={game} layout={layout} kind={kind} button={selected} onChange={(l) => onChange(padOf(l))} />
      <LayoutEditor game={game} pad={pad} kind={kind} onChange={onChange} />
    </>
  );
}
