// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_DrawMenu_801154EC
#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"
#include "padbuttons.h"

// Declared as taking flags as s32 (the definition takes u16): the shipped code in this file needs it.
void Boxing_DrawMenu_801154EC(s32 *m, s32 flags, RECT *r);

extern s16 D_80135E4A_notPaused;
extern s32 D_80135D8C_padPressed;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern u16 D_80135D08_gameFlags;
extern u32 *D_80135D50_hudOt;
extern u16 D_8012ED38_pauseMenu[];
extern u16 D_8012ED44_pauseMenuTraining[];
extern u16 D_8012ED50_pauseMenuVs[];
extern u8 D_8012F198_pauseText[];
extern s16 Boxing_PlaySE_80112038(s16 idx);
extern void Boxing_DrawFrame_80114F98(RECT *r, void *ot, u16 flags);

s32 Boxing_PauseMenu_80115728(void) {
    RECT r;
    u16 *tbl;
    s16 old;
    s16 n;

    if (D_80135E4A_notPaused != 0) {
        if (D_80135D8C_padPressed & PAD_START) {
            D_80135E34_menuCursor = 0;
            D_80135E36_menuTimer = 0;
            Boxing_PlaySE_80112038(2);
            D_80135E4A_notPaused ^= 1;
        }
    } else {
        if (D_80135D8C_padPressed & (PAD_CIRCLE | PAD_CROSS | PAD_START)) {
            Boxing_PlaySE_80112038(2);

            if (D_80135E34_menuCursor == 1) {
                D_80135D08_gameFlags |= 0xC800;
                return 1;
            }

            D_80135E4A_notPaused ^= 1;
        }
    }

    if (D_80135E4A_notPaused != 0) {
        return 0;
    }

    D_80135E36_menuTimer++;
    old = D_80135E34_menuCursor;

    switch (D_80135D08_gameFlags & 0x1010) {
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

    Boxing_PrintText_80104BA4(D_8012F198_pauseText);
    Boxing_DrawMenu_801154EC((s32 *)tbl, D_80135E36_menuTimer, &r);
    r.y = 0x58;
    r.h = 0x3E;
    Boxing_DrawFrame_80114F98(&r, D_80135D50_hudOt + 0xE, 0xF);
    return 0;
}
