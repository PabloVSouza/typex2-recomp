import { useEffect, useState } from "react";
import { padSnapshot } from "@/lib";
import { PAD_ARTS, type PadArt, type PadButton, type PadKind } from "@/lib/data";

export type PadStyle = "auto" | Exclude<PadKind, "generic">;
const STYLE_KEY = "x2.padStyle", ART_KEY = "x2.padArt";

function stored(key: string) {
  try {
    return localStorage.getItem(key);
  } catch {
    return null;
  }
}
function store(key: string, value: string) {
  try {
    localStorage.setItem(key, value);
  } catch {
    /* private mode: kept for this session */
  }
}

function storedStyle(): PadStyle {
  const v = stored(STYLE_KEY);
  return v === "xbox" || v === "playstation" ? v : "auto";
}
function storedArt(): PadArt {
  const v = stored(ART_KEY);
  return PAD_ARTS.includes(v as PadArt) ? (v as PadArt) : "pad";
}

/** The connected controller while the controls page is open: its name, the button names to show
 *  (detected, or the one chosen), the drawing chosen (a controller or an arcade stick layout; both
 *  choices remembered), and the buttons held now (drawn lit). */
export function useGamepad() {
  const [pad, setPad] = useState(() => padSnapshot());
  const [style, setStyleState] = useState<PadStyle>(storedStyle);
  const [art, setArtState] = useState<PadArt>(storedArt);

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
    store(STYLE_KEY, s);
  };
  const setArt = (a: PadArt) => {
    setArtState(a);
    store(ART_KEY, a);
  };

  const kind: PadKind = style === "auto" ? pad.kind : style;
  return { name: pad.name, detected: pad.kind, kind, style, setStyle, art, setArt, held: new Set(pad.held as PadButton[]) };
}
