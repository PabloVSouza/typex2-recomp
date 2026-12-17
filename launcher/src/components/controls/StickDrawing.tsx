import type { KeyboardEvent } from "react";
import { useTranslation } from "react-i18next";
import { buttonLabel, describe, FACE_COLOR, glyphOf, STICK_ROWS, type Layout, type PadArt, type PadButton, type PadKind } from "@/lib/data";
import { cn } from "@/lib/utils";

/** Rows staggered as on a Vewlix panel (the first button lower, the second highest); a single row
 *  arches like a Neo Geo panel. Offsets per column, in the 760 x 330 view. */
const STAGGER: Record<number, number[]> = { 3: [14, 0, 3], 4: [14, 0, 3, 10] };
const ARCH = [10, 0, 0, 10];
const R = 28;

/** The buttons a stick has beyond its rows, along its top edge, in this order. */
const EXTRAS: PadButton[] = ["l1", "r1", "l2", "r2", "l3", "r3", "north", "east", "west", "south"];

/** Where a stick drawing puts each button. */
export function stickSpots(art: Exclude<PadArt, "pad">) {
  const rows = STICK_ROWS[art];
  const spots = new Map<PadButton, { x: number; y: number; r: number }>();
  rows.forEach((row, ri) => {
    const step = row.length === 3 ? 92 : 84;
    const x0 = row.length === 3 ? 340 : 318;
    const dy = rows.length === 1 ? ARCH : STAGGER[row.length];
    const y = rows.length === 1 ? 190 : ri === 0 ? 142 : 232;
    row.forEach((b, i) => spots.set(b, { x: x0 + i * step, y: y + dy[i], r: R }));
  });
  EXTRAS.filter((b) => !spots.has(b)).forEach((b, i) => spots.set(b, { x: 322 + i * 76, y: 58, r: 12 }));
  return spots;
}

/** The order the list under a narrow drawing gives: the rows, then the top edge. */
export const stickOrder = (art: Exclude<PadArt, "pad">) => [...stickSpots(art).keys()];

/** A drawn arcade stick: the lever, the button rows of the chosen layout with what each presses
 *  under it, and the rest of the pad's buttons small along the top beside Coin and Start. Held
 *  buttons light up; clicking (or Enter on) one selects it. Compact: no names (the list has them). */
export function StickDrawing({ game, art, layout, kind, held, selected, onSelect, compact }: {
  game: string; art: Exclude<PadArt, "pad">; layout: Layout; kind: PadKind; held: Set<PadButton>; selected: PadButton | null;
  onSelect: (b: PadButton) => void; compact: boolean;
}) {
  const { t } = useTranslation();
  const spots = stickSpots(art);

  const pick = (b: PadButton) => (e: KeyboardEvent) => {
    if (e.key !== "Enter" && e.key !== " ") return;
    e.preventDefault();
    onSelect(b);
  };

  return (
    <svg viewBox="0 0 760 330" role="group" aria-label={t("controls.diagram")}
      className={cn("mx-auto block w-full select-none font-sans", compact ? "max-w-md" : "max-w-3xl")}>
      <rect x={20} y={20} width={720} height={290} rx={24} className="fill-foreground/[0.03] stroke-foreground/25" strokeWidth={2} />
      {/* the lever moves; Select is the coin (held: the test menu), Start starts */}
      <circle cx={140} cy={200} r={50} className="fill-accent stroke-foreground/20" />
      <rect x={134} y={160} width={12} height={40} rx={6} className="fill-foreground/30" />
      <circle cx={140} cy={158} r={26} className="fill-destructive/80" />
      <g className="fill-accent stroke-foreground/20">
        <rect x={186} y={51} width={36} height={14} rx={7} />
        <rect x={246} y={51} width={36} height={14} rx={7} />
      </g>
      <g className="fill-muted-foreground text-[11px]" textAnchor="middle">
        <text x={140} y={276}>{t("controls.move")}</text>
        <text x={204} y={84}>{t("controls.coin")}</text>
        <text x={264} y={84}>{t("controls.start")}</text>
      </g>
      {[...spots].map(([b, s]) => {
        const c = describe(t, game, layout[b]);
        const on = selected === b;
        const lit = held.has(b);
        const big = s.r === R;
        const color = lit ? "var(--background)" : FACE_COLOR[kind][b];
        // combinations without spaces, to fit under a button
        const name = c.name.replace(/ \+ /g, "+");
        return (
          <g key={b} role="button" tabIndex={0} aria-pressed={on} aria-label={`${buttonLabel(b, kind)}: ${c.name}`}
            onClick={() => onSelect(b)} onKeyDown={pick(b)} className="group cursor-pointer outline-none">
            <circle cx={s.x} cy={s.y} r={s.r} className={lit ? "fill-ring stroke-ring" : "fill-accent stroke-foreground/20"} strokeWidth={big ? 2 : 1} />
            {big && <circle cx={s.x} cy={s.y} r={s.r - 7} className={lit ? "fill-ring" : "fill-secondary"} />}
            <text x={s.x} y={s.y + (big ? 5 : 3.5)} textAnchor="middle" style={color ? { fill: color } : undefined}
              className={cn(big ? "text-[14px]" : "text-[9px]", "font-bold", !color && (lit ? "fill-background" : "fill-muted-foreground"))}>
              {glyphOf(b, kind)}
            </text>
            {on && <circle cx={s.x} cy={s.y} r={s.r + 5} className="fill-none stroke-primary" strokeWidth={2} />}
            {!compact && (
              <text x={s.x} y={s.y + s.r + (big ? 17 : 14)} textAnchor="middle"
                className={cn(big ? "text-[12.5px]" : "text-[10.5px]", "font-semibold group-focus-visible:underline",
                  on ? "fill-primary" : c.empty ? "fill-muted-foreground" : "fill-foreground")}>
                {name}
              </text>
            )}
          </g>
        );
      })}
    </svg>
  );
}
