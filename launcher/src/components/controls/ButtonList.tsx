import { useTranslation } from "react-i18next";
import { describe, FACE_COLOR, glyphOf, type Layout, type PadButton, type PadKind } from "@/lib/data";
import { cn } from "@/lib/utils";

/** Under a drawing too narrow for callouts: its buttons in two columns, each with what it presses,
 *  a button that selects it (held: outlined). */
export function ButtonList({ game, layout, kind, held, selected, onSelect, order }: {
  game: string; layout: Layout; kind: PadKind; held: Set<PadButton>; selected: PadButton | null; onSelect: (b: PadButton) => void; order: PadButton[];
}) {
  const { t } = useTranslation();
  return (
    <div className="mt-2 grid grid-cols-2 gap-1.5" role="group" aria-label={t("controls.diagram")}>
      {order.map((b) => {
        const c = describe(t, game, layout[b]);
        const on = selected === b;
        const color = FACE_COLOR[kind][b];
        return (
          <button key={b} type="button" aria-pressed={on} onClick={() => onSelect(b)}
            className={cn("flex min-h-11 items-center gap-2.5 rounded-lg border px-2.5 py-1.5 text-left",
              on ? "border-primary bg-primary/10" : "border-border bg-secondary/60", held.has(b) && "ring-2 ring-ring")}>
            <span className="flex h-7 min-w-7 shrink-0 items-center justify-center rounded-full bg-accent px-1.5 text-xs font-bold"
              style={color ? { color } : undefined}>{glyphOf(b, kind)}</span>
            <span className="min-w-0 leading-tight">
              <span className={cn("block break-words text-sm font-medium", on ? "text-primary" : c.empty && "text-muted-foreground")}>{c.name}</span>
              {c.hint && <span className="block truncate text-[11px] text-muted-foreground">{c.hint}</span>}
            </span>
          </button>
        );
      })}
    </div>
  );
}
