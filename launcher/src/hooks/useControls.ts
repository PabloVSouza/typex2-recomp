import { useQueryClient } from "@tanstack/react-query";
import { useAction } from "@/hooks/useAction";
import { useAppState } from "@/hooks/useAppState";
import { api, type AppStateData, type Controls } from "@/lib";
import { PAD_ARTS, type PadArt, type PadKind } from "@/lib/data";

const NONE: Controls = { art: "pad", art2: "pad", device: "", device2: "", names: "", pads: {}, own2: false, pads2: {}, keys: "" };
const isArt = (a: string): a is PadArt => PAD_ARTS.includes(a as PadArt);

/** The controller settings (Settings → Controllers) (every game follows them unless it has controls of its own),
 *  saved as they change: the state shows the change at once, the backend rewrites the games. */
export function useControls() {
  const qc = useQueryClient();
  const controls = useAppState().data?.controls ?? NONE;
  const save = useAction((c: Controls) => api.saveControls(c));
  const set = (patch: Partial<Controls>) => {
    const next = { ...controls, ...patch };
    qc.setQueryData<AppStateData>(["state"], (s) => (s ? { ...s, controls: next } : s));
    save.mutate(next);
  };
  /** what player 1 (0) or 2 (1) plays with */
  const artOf = (player: number): PadArt => {
    const a = player ? controls.art2 : controls.art;
    return isArt(a) ? a : "pad";
  };
  const art = artOf(0);
  const names = controls.names === "xbox" || controls.names === "playstation" ? controls.names : "auto";
  /** the button names to show: the ones chosen, else what the controller's name says */
  const kindOf = (detected: PadKind): PadKind => (names === "auto" ? detected : names);
  /** the controller a player chose, by name, "keyboard", or "" (the 1st / 2nd connected) */
  const deviceOf = (player: number) => (player ? controls.device2 : controls.device);
  return { controls, art, artOf, deviceOf, names, kindOf, set };
}
