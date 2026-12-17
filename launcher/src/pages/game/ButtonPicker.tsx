import { useTranslation } from "react-i18next";
import { Row } from "@/components/common";
import { Select, SelectContent, SelectItem, SelectTrigger, SelectValue } from "@/components/ui";
import { actionOf, actionsFor, assign, buttonLabel, type Layout, type PadButton, type PadKind } from "@/lib/data";

const NOTHING = "-";

/** What the button selected on the drawing presses: one of the game's actions, or nothing. */
export function ButtonPicker({ game, layout, kind, button, onChange }: {
  game: string; layout: Layout; kind: PadKind; button: PadButton | null; onChange: (layout: Layout) => void;
}) {
  const { t } = useTranslation();
  if (!button) return <Row title={t("controls.pickTitle")} description={t("controls.pick")} />;
  const keys = layout[button];
  const actions = actionsFor(game);
  const known = actionOf(game, keys);
  const options = [
    { value: NOTHING, label: t("controls.nothing") },
    ...actions.map((a) => ({ value: a.keys, label: `${a.nameKey ? t(a.nameKey) : a.name}${a.hint ? ` · ${t(a.hint)}` : ""}` })),
    // a combination typed by hand that no action names
    ...(keys && !known ? [{ value: keys, label: keys.toUpperCase() }] : []),
  ];
  const value = !keys ? NOTHING : (known?.keys ?? keys);
  return (
    <Row title={t("controls.presses", { button: buttonLabel(button, kind) })} description={t("controls.pick")}>
      <Select value={value} items={options} onValueChange={(v) => v !== null && onChange(assign(layout, button, v === NOTHING ? "" : String(v)))}>
        <SelectTrigger className="w-full bg-secondary sm:w-auto sm:min-w-56">
          <SelectValue />
        </SelectTrigger>
        <SelectContent>
          {options.map((o) => (
            <SelectItem key={o.value} value={o.value}>{o.label}</SelectItem>
          ))}
        </SelectContent>
      </Select>
    </Row>
  );
}
