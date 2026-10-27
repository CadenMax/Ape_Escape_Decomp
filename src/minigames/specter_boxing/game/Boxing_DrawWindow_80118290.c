// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_DrawMenu_801154EC
#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"
#include "padbuttons.h"

// Declared as taking flags as s32 (the definition takes u16): the shipped code in this file needs it.
void Boxing_DrawMenu_801154EC(s32 *m, s32 flags, RECT *r);

extern u32 *D_80135D50_hudOt;
extern s32 D_80135D8C_padPressed;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
// Text strings for Boxing_DrawText_80102150: 0xFF00 (position), x, y, then one halfword per character, 0xFFFF ends it.
// D_8012EEC0_roundClockText is "R" + [4] the round digit + " " + [6] [7] the clock seconds.
extern u16 D_8012EEC0_roundClockText[];
// D_8012EED4_trainingTimeText: a Boxing_DrawText_80102150 string (0xFF00, x, y, characters); [3] [4] the clock seconds.
extern u16 D_8012EED4_trainingTimeText[];
extern void Boxing_DrawFrame_80114F98(RECT *r, void *ot, u16 flags);
extern s16 Boxing_PlaySE_80112038(s16 idx);

// Draws the menu window (Boxing_DrawFrame_80114F98, all borders) around a rect on the HUD OT (D_80135D50_hudOt + 0xE). Boxing_ModeSelect_8010F348 uses it for the 'No analog controller' box. The same file also holds the menu cursor step (up/down, SE 1, confirm SE 2) and the round and timer text setters.
void Boxing_DrawWindow_80118290(RECT *r) {
    Boxing_DrawFrame_80114F98(r, D_80135D50_hudOt + 0xE, 0xF);
}

s32 Boxing_MenuStep_801182B8(u16 *tbl, s16 flag) {
    RECT r;
    s16 old;
    s16 n;
    s16 k;

    D_80135E36_menuTimer++;
    old = D_80135E34_menuCursor;
    n = tbl[0];

    if (D_80135D8C_padPressed & PAD_UP) {
        D_80135E34_menuCursor--;
    }

    if (D_80135D8C_padPressed & PAD_DOWN) {
        D_80135E34_menuCursor++;
    }

    if (D_80135E34_menuCursor < 0) {
        D_80135E34_menuCursor = 0;
    }

    if (D_80135E34_menuCursor >= n) {
        D_80135E34_menuCursor = n - 1;
    }

    if (old != D_80135E34_menuCursor) {
        Boxing_PlaySE_80112038(1);
    }

    k = -1;

    if (*(s32 *)tbl != 1) {
        k = D_80135E36_menuTimer;
    }

    Boxing_DrawMenu_801154EC((s32 *)tbl, k, &r);

    if (flag) {
        Boxing_DrawFrame_80114F98(&r, D_80135D50_hudOt + 0xE, 0xF);
    }

    if (D_80135D8C_padPressed & (PAD_CIRCLE | PAD_CROSS | PAD_START)) {
        Boxing_PlaySE_80112038(2);
        return -1;
    }

    return 0;
}

void Boxing_PrintRoundClock_801183DC(s32 roundNo, s16 secs) {
    D_8012EEC0_roundClockText[4] = roundNo + 0x31;
    D_8012EEC0_roundClockText[6] = secs / 10 + 0x30;
    D_8012EEC0_roundClockText[7] = secs % 10 + 0x30;
    Boxing_PrintText_80104BA4(D_8012EEC0_roundClockText);
}

void Boxing_PrintTrainingTime_80118450(s16 secs) {
    D_8012EED4_trainingTimeText[3] = secs / 10 + 0x30;
    D_8012EED4_trainingTimeText[4] = secs % 10 + 0x30;
    Boxing_PrintText_80104BA4(D_8012EED4_trainingTimeText);
}
