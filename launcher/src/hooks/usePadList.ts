import { useEffect, useState } from "react";
import { useQuery } from "@tanstack/react-query";
import { useAppState } from "@/hooks/useAppState";
import { api, connectedPads, samePad } from "@/lib";

/** The controllers connected, by name, for choosing each player's: as x2-player (SDL) sees them on
 *  the desktop, the names the runtime matches, plus any only the page sees; Android: the page's. */
export function usePadList() {
  const android = !!useAppState().data?.android;
  const sdl = useQuery({ queryKey: ["pads"], queryFn: api.listPads, enabled: !android, refetchInterval: 5000 });
  const [page, setPage] = useState<string[]>(connectedPads);
  useEffect(() => {
    const update = () => setPage((old) => {
      const now = connectedPads();
      return now.join("\n") === old.join("\n") ? old : now;
    });
    const timer = setInterval(update, 1000);
    window.addEventListener("gamepadconnected", update);
    window.addEventListener("gamepaddisconnected", update);
    return () => {
      clearInterval(timer);
      window.removeEventListener("gamepadconnected", update);
      window.removeEventListener("gamepaddisconnected", update);
    };
  }, []);
  const first = sdl.data ?? [];
  return [...first, ...page.filter((p) => !first.some((s) => samePad(s, p)))];
}
