import { useEffect, useState } from "react";
import { useControls } from "@/hooks/useControls";
import { padSnapshot } from "@/lib";
import type { PadButton } from "@/lib/data";

/** A player's controller (the one chosen for them, else the 1st / 2nd connected) while a controls
 *  page is open: its name, what its name says about its button names (padKind), and the buttons
 *  held now (drawn lit). */
export function useGamepad(player = 0) {
  const device = useControls().deviceOf(player);
  const [pad, setPad] = useState(() => padSnapshot(player, device));

  useEffect(() => {
    let frame = 0, last = "";
    const poll = () => {
      const now = padSnapshot(player, device);
      const key = `${now.name}|${now.kind}|${now.held.join()}`;
      if (key !== last) {
        last = key;
        setPad(now);
      }
      frame = requestAnimationFrame(poll);
    };
    poll();
    return () => cancelAnimationFrame(frame);
  }, [player, device]);

  return { name: pad.name, detected: pad.kind, held: new Set(pad.held as PadButton[]) };
}
