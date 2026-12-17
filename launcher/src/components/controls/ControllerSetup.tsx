import { useTranslation } from "react-i18next";
import { Row, SelectRow } from "@/components/common";
import { Tabs, TabsList, TabsTrigger } from "@/components/ui";
import { useControls, useGamepad, usePadList } from "@/hooks";
import { samePad } from "@/lib";

const AUTO = "__auto";

/** A player's controller (0 or 1): which one they play with (a connected controller by name, the
 *  keyboard, or the 1st / 2nd connected), and its button names (as its name says, or chosen; for
 *  both players). */
export function ControllerSetup({ player = 0 }: { player?: number }) {
  const { t } = useTranslation();
  const pad = useGamepad(player);
  const list = usePadList();
  const { deviceOf, names, set } = useControls();
  const device = deviceOf(player);
  const missing = device && device !== "keyboard" && !list.some((p) => samePad(p, device));
  const options = [
    { value: AUTO, label: t(player ? "controls.deviceAuto2" : "controls.deviceAuto1") },
    ...list.map((p) => ({ value: p, label: p })),
    // chosen before and not plugged in now: kept, said so
    ...(missing ? [{ value: device, label: t("controls.deviceMissing", { name: device }) }] : []),
    { value: "keyboard", label: t("controls.deviceKeyboard") },
  ];
  const keyboard = device === "keyboard";
  return (
    <>
      <SelectRow
        title={t("controls.device")}
        description={keyboard ? t("controls.deviceKeyboardText") : pad.name ? t("controls.connected", { name: pad.name }) : t("controls.noPad")}
        value={device || AUTO}
        options={options}
        onChange={(v) => {
          const d = v === AUTO ? "" : String(v);
          set(player ? { device2: d } : { device: d });
        }}
      />
      {!keyboard && (
        <Row
          title={t("controls.buttonNames")}
          description={!pad.name ? t("controls.buttonNamesText") : pad.detected === "generic" && names === "auto" ? t("controls.unknownPad") : t("controls.buttonNamesDetected")}
        >
          <Tabs value={names} onValueChange={(v) => set({ names: v === "auto" ? "" : String(v) })}>
            <TabsList aria-label={t("controls.buttonNames")}>
              <TabsTrigger value="auto">{t("controls.auto")}</TabsTrigger>
              <TabsTrigger value="xbox">Xbox</TabsTrigger>
              <TabsTrigger value="playstation">PlayStation</TabsTrigger>
            </TabsList>
          </Tabs>
        </Row>
      )}
    </>
  );
}
