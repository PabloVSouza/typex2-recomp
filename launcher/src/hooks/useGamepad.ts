import { useEffect, useState } from "react";
import { padSnapshot } from "@/lib";
import type { PadButton } from "@/lib/data";

/** A player's controller while a controls page is open: its name, what its name says about its
 *  button names (padKind), and the buttons held now (drawn lit). */
export function useGamepad(player = 0) {
  const [pad, setPad] = useState(() => padSnapshot(player));

  useEffect(() => {
    let frame = 0, last = "";
    const poll = () => {
      const now = padSnapshot(player);
      const key = `${now.name}|${now.kind}|${now.held.join()}`;
      if (key !== last) {
        last = key;
        setPad(now);
      }
      frame = requestAnimationFrame(poll);
    };
    poll();
    return () => cancelAnimationFrame(frame);
  }, [player]);

  return { name: pad.name, detected: pad.kind, held: new Set(pad.held as PadButton[]) };
}
