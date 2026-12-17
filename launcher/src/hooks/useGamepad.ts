import { useEffect, useState } from "react";
import { padSnapshot } from "@/lib";
import type { PadButton, PadKind } from "@/lib/data";

export type PadStyle = "auto" | Exclude<PadKind, "generic">;
const STYLE_KEY = "x2.padStyle";

function storedStyle(): PadStyle {
  try {
    const v = localStorage.getItem(STYLE_KEY);
    return v === "xbox" || v === "playstation" ? v : "auto";
  } catch {
    return "auto";
  }
}

/** The connected controller while the controls page is open: its name, the button names to show
 *  (detected, or the one chosen: remembered), and the buttons held now (drawn lit). */
export function useGamepad() {
  const [pad, setPad] = useState(() => padSnapshot());
  const [style, setStyleState] = useState<PadStyle>(storedStyle);

  useEffect(() => {
    let frame = 0, last = "";
    const poll = () => {
      const now = padSnapshot();
      const key = `${now.name}|${now.kind}|${now.held.join()}`;
      if (key !== last) {
        last = key;
        setPad(now);
      }
      frame = requestAnimationFrame(poll);
    };
    poll();
    return () => cancelAnimationFrame(frame);
  }, []);

  const setStyle = (s: PadStyle) => {
    setStyleState(s);
    try {
      localStorage.setItem(STYLE_KEY, s);
    } catch {
      /* private mode: kept for this session */
    }
  };

  const kind: PadKind = style === "auto" ? pad.kind : style;
  return { name: pad.name, detected: pad.kind, kind, style, setStyle, held: new Set(pad.held as PadButton[]) };
}
