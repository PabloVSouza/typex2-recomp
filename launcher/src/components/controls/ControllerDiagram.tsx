import { useLayoutEffect, useRef, useState } from "react";
import type { Layout, PadArt, PadButton, PadKind } from "@/lib/data";
import { ButtonList } from "@/components/controls/ButtonList";
import { PadDrawing } from "@/components/controls/PadDrawing";
import { StickDrawing, stickOrder } from "@/components/controls/StickDrawing";

/** Narrower than this (a phone, a tablet upright beside the menu), the drawing's names would be
 *  too small to read: the drawing alone, larger, then a list of its buttons. */
const COMPACT_BELOW = 600;
/** the list under a compact pad, read in rows of two: each left button beside its right one */
const PAD_LIST: PadButton[] = ["l1", "r1", "l2", "r2", "north", "east", "west", "south", "l3", "r3"];

/** The chosen drawing (a controller or an arcade stick layout) with what each button presses in
 *  this game; in a narrow page, with the list of its buttons under it. */
export function ControllerDiagram({ game, art, layout, kind, held, selected, onSelect }: {
  game: string; art: PadArt; layout: Layout; kind: PadKind; held: Set<PadButton>; selected: PadButton | null; onSelect: (b: PadButton) => void;
}) {
  const box = useRef<HTMLDivElement>(null);
  const [width, setWidth] = useState(0);
  useLayoutEffect(() => {
    const el = box.current;
    if (!el) return;
    setWidth(el.clientWidth);
    const ro = new ResizeObserver(() => setWidth(el.clientWidth));
    ro.observe(el);
    return () => ro.disconnect();
  }, []);
  const compact = width > 0 && width < COMPACT_BELOW;
  const props = { game, layout, kind, held, selected, onSelect };

  return (
    <div ref={box}>
      {art === "pad" ? <PadDrawing {...props} compact={compact} /> : <StickDrawing {...props} art={art} compact={compact} />}
      {compact && <ButtonList {...props} order={art === "pad" ? PAD_LIST : stickOrder(art)} />}
    </div>
  );
}
