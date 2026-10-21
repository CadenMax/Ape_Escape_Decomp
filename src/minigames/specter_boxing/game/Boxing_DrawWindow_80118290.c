#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
} Txt;

extern u8 *D_80135D50_hudOt;
extern s32 D_80135D8C_padPressed;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern Txt D_8012EEC0_roundClockText;
extern Txt D_8012EED4_trainingTimeText;
extern void Boxing_DrawFrame_80114F98(Rect *, u8 *, s32);
extern void Boxing_PlaySE_80112038(s32);
extern void Boxing_DrawMenu_801154EC(u16 *, s32, Rect *);
extern void Boxing_PrintText_80104BA4(Txt *);

// Draws the menu window (Boxing_DrawFrame_80114F98, all borders) around a rect on the HUD OT (D_80135D50_hudOt + 0x38). Boxing_ModeSelect_8010F348 uses it for the 'No analog controller' box. The same file also holds the menu cursor step (up/down, SE 1, confirm SE 2) and the round and timer text setters.
void Boxing_DrawWindow_80118290(Rect *r) {
    Boxing_DrawFrame_80114F98(r, D_80135D50_hudOt + 0x38, 0xF);
}

s32 func_801182B8(u16 *tbl, s16 flag) {
    Rect r;
    s16 old;
    s16 n;
    s16 k;

    D_80135E36_menuTimer++;
    old = D_80135E34_menuCursor;
    n = tbl[0];

    if (D_80135D8C_padPressed & 0x1000) {
        D_80135E34_menuCursor--;
    }

    if (D_80135D8C_padPressed & 0x4000) {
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

    Boxing_DrawMenu_801154EC(tbl, k, &r);

    if (flag) {
        Boxing_DrawFrame_80114F98(&r, D_80135D50_hudOt + 0x38, 0xF);
    }

    if (D_80135D8C_padPressed & 0x860) {
        Boxing_PlaySE_80112038(2);
        return -1;
    }

    return 0;
}

void func_801183DC(s32 roundNo, s16 secs) {
    D_8012EEC0_roundClockText.unk8 = roundNo + 0x31;
    D_8012EEC0_roundClockText.unkC = secs / 10 + 0x30;
    D_8012EEC0_roundClockText.unkE = secs % 10 + 0x30;
    Boxing_PrintText_80104BA4(&D_8012EEC0_roundClockText);
}

void func_80118450(s16 secs) {
    D_8012EED4_trainingTimeText.unk6 = secs / 10 + 0x30;
    D_8012EED4_trainingTimeText.unk8 = secs % 10 + 0x30;
    Boxing_PrintText_80104BA4(&D_8012EED4_trainingTimeText);
}
