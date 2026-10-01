#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern s16 D_800BCF46_notPaused;
extern s32 D_800BCE88_padPressed;
extern s16 D_800BCF30_menuCursor;
extern s16 D_800BCF32_menuTimer;
extern u16 D_800BCE04_gameFlags;
extern u8 *D_800BCE4C_hudOt;
extern u16 D_8012ED38_pauseMenu[];
extern u16 D_8012ED44_pauseMenuTraining[];
extern u16 D_8012ED50_pauseMenuVs[];
extern u8 D_8012F198_pauseText[];
extern void Boxing_PlaySE_80112038(s32);
extern void Boxing_PrintText_80104BA4(u8 *);
extern void Boxing_DrawMenu_801154EC(u16 *, s32, Rect *);
extern void Boxing_DrawFrame_80114F98(Rect *, u8 *, s32);

s32 Boxing_PauseMenu_80115728(void) {
    Rect r;
    u16 *tbl;
    s16 old;
    s16 n;

    if (D_800BCF46_notPaused != 0) {
        if (D_800BCE88_padPressed & 0x800) {
            D_800BCF30_menuCursor = 0;
            D_800BCF32_menuTimer = 0;
            Boxing_PlaySE_80112038(2);
            D_800BCF46_notPaused ^= 1;
        }
    } else {
        if (D_800BCE88_padPressed & 0x860) {
            Boxing_PlaySE_80112038(2);
            if (D_800BCF30_menuCursor == 1) {
                D_800BCE04_gameFlags |= 0xC800;
                return 1;
            }
            D_800BCF46_notPaused ^= 1;
        }
    }
    if (D_800BCF46_notPaused != 0) {
        return 0;
    }
    D_800BCF32_menuTimer++;
    old = D_800BCF30_menuCursor;
    switch (D_800BCE04_gameFlags & 0x1010) {
    default:
        tbl = D_8012ED38_pauseMenu;
        break;
    case 0x10:
        tbl = D_8012ED44_pauseMenuTraining;
        break;
    case 0x1000:
        tbl = D_8012ED50_pauseMenuVs;
        break;
    }
    n = tbl[0];
    if (D_800BCE88_padPressed & 0x1000) {
        D_800BCF30_menuCursor--;
    }
    if (D_800BCE88_padPressed & 0x4000) {
        D_800BCF30_menuCursor++;
    }
    if (D_800BCF30_menuCursor < 0) {
        D_800BCF30_menuCursor = 0;
    }
    if (D_800BCF30_menuCursor >= n) {
        D_800BCF30_menuCursor = n - 1;
    }
    if (old != D_800BCF30_menuCursor) {
        Boxing_PlaySE_80112038(1);
    }
    Boxing_PrintText_80104BA4(D_8012F198_pauseText);
    Boxing_DrawMenu_801154EC(tbl, D_800BCF32_menuTimer, &r);
    r.y = 0x58;
    r.h = 0x3E;
    Boxing_DrawFrame_80114F98(&r, D_800BCE4C_hudOt + 0x38, 0xF);
    return 0;
}
