// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_DrawMenu_801154EC
#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"
#include "padbuttons.h"

// Declared as taking flags as s32 (the definition takes u16): the shipped code in this file needs it.
void Boxing_DrawMenu_801154EC(s32 *m, s32 flags, RECT *r);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u16 D_8012ED38_pauseMenu[];
extern u16 D_8012ED44_pauseMenuTraining[];
extern u16 D_8012ED50_pauseMenuVs[];
u8 D_8012F198_pauseText[] = {
    3, 255, 160, 128, 88, 0, 45, 0, 80, 0, 65, 0, 85, 0, 83, 0, 69, 0, 45, 0, 255, 255, 0, 0, 0, 255, 160, 128,
    112, 0, 67, 0, 79, 0, 78, 0, 84, 0, 73, 0, 78, 0, 85, 0, 69, 0, 255, 255,
};

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135E34_menuCursor = 0;
s16 D_80135E36_menuTimer = 0;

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
    case BOXING_GAME_TRAINING:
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
