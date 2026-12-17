/** What the controller and arcade stick drawings share: the drawings to choose from, the face
 *  buttons' colours, the name drawn on a button and the text for what it presses. */
import type { TFunction } from "i18next";
import { actionOf, buttonLabel, family, layoutOf, padOf, type Family, type PadButton, type PadKind } from "@/lib/data/controls";

/** The drawing: a controller, or an arcade stick with its buttons in one row of four, or two rows
 *  of three or four (common 8-button order, or the L1 / L2 buttons leading each row). */
export type PadArt = "pad" | "stick4" | "stick33" | "stick44" | "stick44l";
export const PAD_ARTS: PadArt[] = ["pad", "stick4", "stick33", "stick44", "stick44l"];

/** A stick's rows, left to right, as the pad buttons they send (RetroPad positions: west is
 *  Xbox X, north is Xbox Y). A 4-button Neo Geo style stick sends A B X Y. */
export const STICK_ROWS: Record<Exclude<PadArt, "pad">, PadButton[][]> = {
  stick4: [["south", "east", "west", "north"]],
  stick33: [["west", "north", "r1"], ["south", "east", "r2"]],
  stick44: [["west", "north", "r1", "l1"], ["south", "east", "r2", "l2"]],
  stick44l: [["l1", "west", "north", "r1"], ["l2", "south", "east", "r2"]],
};

/** The face buttons' colours on each kind of pad (PlayStation's symbols, Xbox's letters). */
export const FACE_COLOR: Record<PadKind, Partial<Record<PadButton, string>>> = {
  xbox: { south: "#4ade80", east: "#f87171", west: "#60a5fa", north: "#facc15" },
  playstation: { south: "#7aa7ff", east: "#ff6b81", west: "#f39ad9", north: "#4fd1a5" },
  generic: {},
};

/** The name drawn on a button: with no controller seen, the Xbox one (the list shows both). */
export const glyphOf = (b: PadButton, kind: PadKind) => buttonLabel(b, kind === "generic" ? "xbox" : kind);

/** What a button presses in the game, for a callout: the action's name and hint. */
export function describe(t: TFunction, game: string, keys: string) {
  const action = actionOf(game, keys);
  const name = !keys ? t("controls.nothing") : action ? (action.nameKey ? t(action.nameKey) : (action.name ?? keys)) : keys.toUpperCase();
  return { name, hint: action?.hint ? t(action.hint) : "", empty: !keys };
}

/** Each game family's layout for a stick, as the 8-button presets in docs/Controls.md: KOF's A C
 *  over B D, SF4's punches over kicks, BlazBlue's Type B panel (A B C, D under A). Buttons a
 *  stick has beyond its rows keep the game's default. */
export const STICK_PRESETS: Record<Family, Record<Exclude<PadArt, "pad">, string>> = {
  kof: {
    stick4: "south=a,east=b,west=c,north=d",
    stick33: "west=a,north=c,r1=cd,south=b,east=d,r2=ab",
    stick44: "west=a,north=c,r1=cd,l1=bcd,south=b,east=d,r2=ab,l2=abc",
    stick44l: "l1=a,west=c,north=cd,r1=bcd,l2=b,south=d,east=ab,r2=abc",
  },
  sf4: {
    stick4: "south=1,east=2,west=4,north=5",
    stick33: "west=1,north=2,r1=3,south=4,east=5,r2=6",
    stick44: "west=1,north=2,r1=3,l1=123,south=4,east=5,r2=6,l2=456",
    stick44l: "l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6",
  },
  bb: {
    stick4: "south=1,east=2,west=3,north=4",
    stick33: "west=1,north=2,r1=3,south=4,east=23,r2=12",
    stick44: "west=1,north=2,r1=3,l1=123,south=4,east=23,r2=12,l2=1234",
    stick44l: "l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234",
  },
};

/** A layout for every kind of controller: the game's default (a controller) or a stick's preset. */
export const artLayout = (game: string, art: PadArt) => padOf(layoutOf(game, art === "pad" ? "" : STICK_PRESETS[family(game)][art]));

/** Which of those layouts `pad` is (null: changed button by button). */
export function artOfLayout(game: string, pad: string): PadArt | null {
  const full = padOf(layoutOf(game, pad));
  return PAD_ARTS.find((a) => artLayout(game, a) === full) ?? null;
}
