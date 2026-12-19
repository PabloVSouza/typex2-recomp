/* Gamepad face/shoulder buttons → cabinet buttons, shared by both front ends.
 *
 * The default is KOF XII / XIII's Xbox 360 and PS3 pad: left face A (light
 * punch), bottom B (light kick), top C (heavy punch), right D (heavy kick),
 * L1 A+C, L2 B+D, R1 A+B (evade), R2 C+D (blowback), the same in every KOF.
 * L3 / R3 do nothing (frontends often use them as hotkeys). Coin (Select /
 * Back) held for X2_PAD_HOLD_SECONDS presses the cabinet's Test switch.
 *
 * Other games get their own default (x2_game->id), from their console versions:
 * SSF4 AE punches on Y X R1, kicks on B A R2, L1 / L2 = three punches / kicks;
 * BlazBlue CS (PS3) A B C D on X Y B A, R1 = B+C, R2 = A+B, L1 = A+B+C,
 * L2 = A+B+C+D (Calamity Trigger, Chaos Breaker, Samurai Shodown EoD too);
 * Persona 4 Arena A B C D on X A Y B, shoulders as BlazBlue.
 *
 * X2_PAD overrides the map as "button=keys" pairs, e.g.
 *   X2_PAD=south=b,east=ab,west=d,north=cd,l1=c,r1=bcd,l2=a,r2=abc,l3=t,b7=k
 * buttons: south east west north l1 r1 l2 r2 l3 r3 (the pad's ten); back start
 * misc (Share / Capture) p1-p4 (paddles); b0-b31, a controller's buttons by number as
 * the device reports them (a cabinet encoder SDL has no gamepad mapping for, or a
 * button the mapping leaves out). Keys: any of a b c d e f (KOF's A-F), 1-6 (cabinet
 * SHOT1-6, any game), s (Start), k (coin; held: Test), t (Test), v (Service), or "-"
 * for nothing. Back is coin and Start is Start unless X2_PAD says otherwise.
 * Positions are physical: south = bottom face button (RetroPad B, Xbox A), east =
 * right (RetroPad A), west = left (RetroPad Y), north = top (RetroPad X). The letters
 * are KOF's A-F, which sit on cabinet SHOT1 (A), SHOT4 (B), SHOT2 (C), SHOT5 (D),
 * plus E F on the spare SHOT3, SHOT6; see jvs.h. */
#pragma once
#include <stdbool.h>
#include <stdint.h>

enum {
    X2P_SOUTH,
    X2P_EAST,
    X2P_WEST,
    X2P_NORTH,
    X2P_L1,
    X2P_R1,
    X2P_L2,
    X2P_R2,
    X2P_L3,
    X2P_R3,
    X2P_PAD10, /* the pad's ten: the keyboard and RetroPad have these */
    X2P_BACK = X2P_PAD10,
    X2P_START,
    X2P_MISC,
    X2P_PADDLE1,
    X2P_PADDLE2,
    X2P_PADDLE3,
    X2P_PADDLE4,
    X2P_RAW, /* b0: raw button 0 */
    X2P_RAW_COUNT = 32,
    X2P_COUNT = X2P_RAW + X2P_RAW_COUNT
};

/* pseudo player bit for the Test switch (a system input, not a player one);
 * bit 0 is unused by the JVS player word */
#define X2_PAD_TEST 0x0001
/* pseudo player bit for coin (k): the front ends turn it into the coin input */
#define X2_PAD_COIN         0x0002
#define X2_PAD_HOLD_SECONDS 2.0

/* JVS player bits for each button (read X2_PAD on first call): player 1's */
const uint16_t *x2_padmap(void);
/* the same for player 0 or 1: player 2 reads X2_PAD2 when it is set, else X2_PAD (same syntax) */
const uint16_t *x2_padmap_player(int player);
/* X2_PAD / X2_PAD2 changed (the libretro core options): the next x2_padmap() reads them again */
void x2_padmap_reload(void);
/* "A+B" style label of a bit set ("-" if none), for input descriptors */
void x2_padmap_label(uint16_t bits, char out[16]);
/* a button's X2_PAD name (X2P_*: "south", "back", "b7", ...) */
void x2_padmap_button_name(int i, char out[8]);
/* KOF's button A..F (0..5) as cabinet switch bits for the running game (KOF XII: SHOT1 4 2 5 3 6;
   KOF 2002 UM: SHOT1-6); 0 out of range */
uint16_t x2_kof_button(int i);
/* true once coin has been held long enough to mean Test (one slot per player) */
bool x2_padmap_hold_test(int slot, bool coin_down);
/* X2_INPUT="frame:keys,frame:keys,..." scripted input for automated tests; each
 * entry holds from its frame until the next. keys: c coin 1, s start 1, u d l r,
 * a b x y 5 6 = cabinet SHOT1-6 (KOF: A C - B D -), v service, t test (returned),
 * p draw capture, '-' nothing; upper case C S U D L R A B X Y act for player 2.
 * Adds to *p1 / *coin1 / *p2 / *coin2. */
bool x2_script_input(uint64_t frame, uint16_t *p1, bool *coin1, uint16_t *p2, bool *coin2);
/* the game's touch buttons: slots 0-3 the top row, 4-7 the bottom row, left to right (label
 * NULL: no button there), with the cabinet buttons each presses; X2_TOUCH_BUTTONS (padmap.c) */
void x2_touch_buttons(const char *label[8], uint16_t bits[8]);
