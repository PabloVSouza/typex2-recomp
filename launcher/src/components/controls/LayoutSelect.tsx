import { useTranslation } from "react-i18next";
import { SelectRow } from "@/components/common";
import { PAD_ARTS, type PadArt } from "@/lib/data";

const CUSTOM = "__custom";

/** The layouts to choose from: a controller with the game's default, or an arcade stick with the
 *  game's buttons on its rows; "Custom" once buttons were changed one by one. */
export function LayoutSelect({ value, onChange }: { value: PadArt | null; onChange: (art: PadArt) => void }) {
  const { t } = useTranslation();
  return (
    <SelectRow
      title={t("controls.layout")}
      description={t("controls.layoutText")}
      value={value ?? CUSTOM}
      options={[
        ...PAD_ARTS.map((a) => ({ value: a, label: a === "pad" ? t("controls.padDefault") : t(`controls.arts.${a}`) })),
        ...(value ? [] : [{ value: CUSTOM, label: t("controls.custom") }]),
      ]}
      onChange={(v) => v !== CUSTOM && onChange(v as PadArt)}
    />
  );
}
