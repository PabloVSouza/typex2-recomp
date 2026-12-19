import type { PadKind } from "@/lib/data";

/** Android: the layout editor reads a controller button from the page (the Gamepad API's standard
 *  mapping), as there is no x2-player there. Resolves with the X2_PAD name of the first button
 *  newly pressed, or null after `timeout` ms. */
const STANDARD: Record<number, string> = { 0: "south", 1: "east", 2: "west", 3: "north", 4: "l1", 5: "r1", 6: "l2", 7: "r2", 8: "back", 9: "start", 10: "l3", 11: "r3" };
/** A pad Android doesn't know (an arcade stick) has no standard mapping: its face buttons and
 *  shoulders keep the standard numbers, but L2 / R2 are triggers on axes 4 / 5, resting at -1 and
 *  at +1 when pressed. */
const TRIGGER_AXES: [number, string][] = [[4, "l2"], [5, "r2"]];

/** Controller navigation (useControllerNav) stands aside while a button is being read here. */
export const padNav = { paused: false };

/** The Android app also reports every controller button and trigger itself (MainActivity calls
 *  window.x2PadButton with its X2_PAD name): the WebView's Gamepad API shows some pads only after
 *  certain presses. */
const nativePresses = new Set<(name: string) => void>();
/** the buttons the Android app reports held */
const nativeDown = new Set<string>();
(window as unknown as { x2PadButton?: (name: string, down: boolean) => void }).x2PadButton = (name, down) => {
  if (down) nativeDown.add(name);
  else nativeDown.delete(name);
  if (down) for (const f of [...nativePresses]) f(name);
};

/** The X2_PAD names of the buttons down on one pad. */
function pressedOn(p: Gamepad): string[] {
  const out: string[] = [];
  p.buttons.forEach((b, i) => b.pressed && i in STANDARD && out.push(STANDARD[i]));
  if (p.mapping !== "standard") for (const [a, name] of TRIGGER_AXES) if ((p.axes[a] ?? -1) > 0.5) out.push(name);
  return out;
}

const getGamepads = () => [...(navigator.getGamepads?.() ?? [])];

/** The X2_PAD names of the buttons down on every connected pad. */
function pressedNames(): string[] {
  return getGamepads().flatMap((p) => (p ? pressedOn(p) : []));
}

/** What a controller's name (the Gamepad API's id: "Xbox Wireless Controller", "DualSense Wireless
 *  Controller", "054c-0ce6-...", "... Vendor: 045e ...") says about its button names. */
export function padKind(id: string): PadKind {
  if (/054c|sony|playstation|dualshock|dualsense|\bps[345]\b|^wireless controller/i.test(id)) return "playstation";
  if (/045e|xbox|xinput|microsoft/i.test(id)) return "xbox";
  return "generic";
}

/** A controller's name without the browser's vendor / mapping notes. */
export const padName = (id: string) => id.replace(/\s*\((?:STANDARD GAMEPAD|Vendor|XInput).*\)\s*$/i, "").replace(/^[0-9a-f]{4}-[0-9a-f]{4}-/i, "").trim();

/** Whether two spellings name the same controller (as the runtime matches X2_PLAYER1 / 2: case
 *  ignored, either containing the other). */
export function samePad(a: string, b: string) {
  const x = a.toLowerCase(), y = b.toLowerCase();
  return !!x && !!y && (x.includes(y) || y.includes(x));
}

/** The names of the controllers connected, as the page sees them. */
export const connectedPads = () => getGamepads().filter((p): p is Gamepad => !!p?.connected).map((p) => padName(p.id));

/** A player's controller: the one named in `device`, none for "keyboard", else as the games pick
 *  them (player 1 the first connected, player 2 the second); its name, and the X2_PAD names of its
 *  buttons held (the Android app's own reports count for player 1). */
export function padSnapshot(player = 0, device = ""): { name: string | null; kind: PadKind; held: string[] } {
  const pads = getGamepads().filter((p): p is Gamepad => !!p?.connected);
  const pad = device === "keyboard" ? null : device ? (pads.find((p) => samePad(padName(p.id), device)) ?? null) : (pads[player] ?? null);
  const id = pad?.id ?? "";
  const name = padName(id) || null;
  // a chosen controller not seen by the page yet still names its buttons
  return { name, kind: padKind(id || device), held: [...new Set([...(pad ? pressedOn(pad) : []), ...(player === 0 && device !== "keyboard" ? nativeDown : [])])] };
}

export function readGamepadButton(timeout = 10000): Promise<string | null> {
  const held = new Set(pressedNames()); // buttons already down (the one that pressed Assign) don't count
  const end = performance.now() + timeout;
  padNav.paused = true;
  return new Promise((done) => {
    let over = false;
    const finish = (v: string | null) => {
      if (over) return;
      over = true;
      nativePresses.delete(onNative);
      setTimeout(() => (padNav.paused = false), 400); // the button's release is not a press
      done(v);
    };
    const onNative = (name: string) => finish(name);
    nativePresses.add(onNative);
    const poll = () => {
      if (over) return;
      const now = pressedNames();
      const fresh = now.find((n) => !held.has(n));
      if (fresh !== undefined) return finish(fresh);
      for (const n of [...held]) if (!now.includes(n)) held.delete(n);
      if (performance.now() > end) return finish(null);
      requestAnimationFrame(poll);
    };
    poll();
  });
}
