import { useLayoutEffect, useRef, useState, type KeyboardEvent, type ReactNode } from "react";
import { useTranslation } from "react-i18next";
import { actionOf, buttonLabel, type Layout, type PadButton, type PadKind } from "@/lib/data";
import { cn } from "@/lib/utils";

/** Where each button sits on the drawing (a 760 x 330 view, the pad centred on x = 380) and the
 *  side and height of its callout. */
const SPOTS: Record<PadButton, { x: number; y: number; side: "l" | "r"; ly: number }> = {
  l2: { x: 255, y: 40, side: "l", ly: 34 },
  l1: { x: 255, y: 68, side: "l", ly: 82 },
  l3: { x: 305, y: 215, side: "l", ly: 270 },
  r2: { x: 505, y: 40, side: "r", ly: 34 },
  r1: { x: 505, y: 68, side: "r", ly: 82 },
  north: { x: 510, y: 128, side: "r", ly: 124 },
  east: { x: 542, y: 160, side: "r", ly: 162 },
  west: { x: 478, y: 160, side: "r", ly: 200 },
  south: { x: 510, y: 192, side: "r", ly: 238 },
  r3: { x: 455, y: 215, side: "r", ly: 276 },
};
const ORDER: PadButton[] = ["l2", "l1", "l3", "r2", "r1", "north", "east", "west", "south", "r3"];
const LEFT_X = 132, RIGHT_X = 628;
/** Narrower than this (a phone, a tablet upright beside the menu), the callouts would be too small
 *  to read: the pad alone, larger, then a list of its buttons. */
const COMPACT_BELOW = 600;

/** The face buttons' colours on each kind of pad (PlayStation's symbols, Xbox's letters). */
/** the list under a compact pad, read in rows of two: each left button beside its right one */
const LIST: PadButton[] = ["l1", "r1", "l2", "r2", "north", "east", "west", "south", "l3", "r3"];

const FACE_COLOR: Record<PadKind, Partial<Record<PadButton, string>>> = {
  xbox: { south: "#4ade80", east: "#f87171", west: "#60a5fa", north: "#facc15" },
  playstation: { south: "#7aa7ff", east: "#ff6b81", west: "#f39ad9", north: "#4fd1a5" },
  generic: {},
};

const BODY =
  "M250,84 h260 c40,0 60,20 70,60 l26,120 c8,38 -20,60 -46,52 c-22,-6 -36,-40 -58,-60 h-244 " +
  "c-22,20 -36,54 -58,60 c-26,8 -54,-14 -46,-52 l26,-120 c10,-40 30,-60 70,-60z";

/** A drawn controller: each button with what it presses in this game beside it (in a narrow page,
 *  in a list under the pad). Held buttons light up; clicking (or Enter on) one selects it for the
 *  picker below. */
export function ControllerDiagram({ game, layout, kind, held, selected, onSelect }: {
  game: string; layout: Layout; kind: PadKind; held: Set<PadButton>; selected: PadButton | null; onSelect: (b: PadButton) => void;
}) {
  const { t } = useTranslation();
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

  const callout = (b: PadButton) => {
    const keys = layout[b];
    const action = actionOf(game, keys);
    const name = !keys ? t("controls.nothing") : action ? (action.nameKey ? t(action.nameKey) : action.name) : keys.toUpperCase();
    const hint = action?.hint ? t(action.hint) : "";
    return { name, hint, empty: !keys };
  };

  const pick = (b: PadButton) => (e: KeyboardEvent) => {
    if (e.key !== "Enter" && e.key !== " ") return;
    e.preventDefault();
    onSelect(b);
  };

  const shape = (b: PadButton): ReactNode => {
    const { x, y } = SPOTS[b];
    const lit = held.has(b);
    const fill = lit ? "fill-ring stroke-ring" : "fill-accent stroke-foreground/20";
    // no pad seen: the drawing shows the Xbox names (the callouts and the picker show both)
    const glyph = buttonLabel(b, kind === "generic" ? "xbox" : kind);
    const color = lit ? "var(--background)" : FACE_COLOR[kind][b];
    if (b === "l1" || b === "r1")
      return (
        <>
          <rect x={x - 40} y={y - 8} width={80} height={16} rx={8} className={fill} />
          <text x={x} y={y + 3.5} textAnchor="middle" className={cn("text-[10px] font-semibold", lit ? "fill-background" : "fill-muted-foreground")}>{glyph}</text>
        </>
      );
    if (b === "l2" || b === "r2")
      return (
        <>
          <rect x={x - 30} y={y - 14} width={60} height={26} rx={10} className={fill} />
          <text x={x} y={y + 4} textAnchor="middle" className={cn("text-[11px] font-semibold", lit ? "fill-background" : "fill-muted-foreground")}>{glyph}</text>
        </>
      );
    const r = b === "l3" || b === "r3" ? 22 : 14;
    return (
      <>
        <circle cx={x} cy={y} r={r} className={fill} />
        {r === 22 && <circle cx={x} cy={y} r={14} className={lit ? "fill-ring" : "fill-secondary"} />}
        <text x={x} y={y + 4.5} textAnchor="middle" style={color ? { fill: color } : undefined}
          className={cn("text-[13px] font-bold", !color && "fill-muted-foreground")}>{glyph}</text>
      </>
    );
  };

  // the selected button's outline
  const ring = (b: PadButton) => {
    const { x, y } = SPOTS[b];
    const cls = "fill-none stroke-primary";
    if (b === "l1" || b === "r1") return <rect x={x - 44} y={y - 12} width={88} height={24} rx={12} className={cls} strokeWidth={2} />;
    if (b === "l2" || b === "r2") return <rect x={x - 34} y={y - 18} width={68} height={34} rx={13} className={cls} strokeWidth={2} />;
    return <circle cx={x} cy={y} r={b === "l3" || b === "r3" ? 27 : 19} className={cls} strokeWidth={2} />;
  };

  return (
    <div ref={box}>
    <svg viewBox={compact ? "148 18 464 306" : "0 0 760 330"} role="group" aria-label={t("controls.diagram")}
      className={cn("mx-auto block w-full select-none font-sans", compact ? "max-w-md" : "max-w-3xl")}>
      <path d={BODY} className="fill-foreground/[0.03] stroke-foreground/25" strokeWidth={2} />
      {/* fixed roles: the d-pad moves, Back is the coin (held: the test menu), Start starts */}
      <g className="fill-accent stroke-foreground/20">
        <rect x={241} y={133} width={18} height={54} rx={3} />
        <rect x={223} y={151} width={54} height={18} rx={3} />
        <rect x={322} y={124} width={26} height={12} rx={6} />
        <rect x={412} y={124} width={26} height={12} rx={6} />
      </g>
      <g className="fill-muted-foreground text-[11px]" textAnchor="middle">
        <text x={250} y={206}>{t("controls.move")}</text>
        <text x={335} y={152}>{t("controls.coin")}</text>
        <text x={425} y={152}>{t("controls.start")}</text>
      </g>
      {ORDER.map((b) => {
        const s = SPOTS[b];
        const c = callout(b);
        const left = s.side === "l";
        const lx = left ? LEFT_X : RIGHT_X;
        const on = selected === b;
        return (
          <g key={b} role="button" tabIndex={0} aria-pressed={on} aria-label={`${buttonLabel(b, kind)}: ${c.name}`}
            onClick={() => onSelect(b)} onKeyDown={pick(b)} className="group cursor-pointer outline-none">
            {!compact && <polyline points={`${s.x},${s.y} ${left ? lx + 30 : lx - 30},${s.ly} ${lx + (left ? 6 : -6)},${s.ly}`} fill="none" strokeWidth={1}
              className={on ? "stroke-primary" : "stroke-foreground/15 group-hover:stroke-muted-foreground"} />}
            {shape(b)}
            {on && ring(b)}
            {!compact && <text x={lx} y={s.ly + (c.hint ? -1 : 4)} textAnchor={left ? "end" : "start"}
              className={cn("text-[13px] font-semibold group-focus-visible:underline", on ? "fill-primary" : c.empty ? "fill-muted-foreground" : "fill-foreground")}>
              {c.name}
            </text>}
            {!compact && c.hint && (
              <text x={lx} y={s.ly + 13} textAnchor={left ? "end" : "start"} className="fill-muted-foreground text-[10.5px]">{c.hint}</text>
            )}
          </g>
        );
      })}
    </svg>
    {compact && (
      <div className="mt-2 grid grid-cols-2 gap-1.5" role="group" aria-label={t("controls.diagram")}>
        {LIST.map((b) => {
          const c = callout(b);
          const on = selected === b;
          const color = FACE_COLOR[kind][b];
          return (
            <button key={b} type="button" aria-pressed={on} onClick={() => onSelect(b)}
              className={cn("flex min-h-11 items-center gap-2.5 rounded-lg border px-2.5 py-1.5 text-left",
                on ? "border-primary bg-primary/10" : "border-border bg-secondary/60", held.has(b) && "ring-2 ring-ring")}>
              <span className="flex h-7 min-w-7 shrink-0 items-center justify-center rounded-full bg-accent px-1.5 text-xs font-bold"
                style={color ? { color } : undefined}>{buttonLabel(b, kind === "generic" ? "xbox" : kind)}</span>
              <span className="min-w-0 leading-tight">
                <span className={cn("block text-sm font-medium break-words", on ? "text-primary" : c.empty && "text-muted-foreground")}>{c.name}</span>
                {c.hint && <span className="block truncate text-[11px] text-muted-foreground">{c.hint}</span>}
              </span>
            </button>
          );
        })}
      </div>
    )}
    </div>
  );
}
