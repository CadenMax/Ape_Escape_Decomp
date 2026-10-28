#include "ctx.h"
#include "mini2_inline.h"
#include "padbuttons.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u16 *D_8012EDE4_titleMenus[];
MenuTxt D_8012F094_pressStartText = { { 0, 255, 160, 128, 100, 0 }, 80, 114, { 101, 0 }, 115, 115 };

s16 Boxing_TitleMenu_801168C0(s16 arg) {
    u16 *tbl;
    s32 x;

    if (arg != 0) {
        tbl = D_8012EDE4_titleMenus[arg - 1];
        if (menu_step(tbl, 1)) {
            if ((u16)D_80135E34_menuCursor < tbl[0]) {
                x = ((s32 *)tbl)[D_80135E34_menuCursor + *(s32 *)tbl + 1];
                if (x >= -0x10) {
                    return x;
                }

                if ((x & 0xFFFFF000) == 0xFFFFF000) {
                    D_80135D04_options ^= 1 << x;
                    Boxing_ApplySoundMode_8011218C();
                } else {
                    arg = x & 0xFF;
                    D_80135E34_menuCursor = (x >> 8) & 0xFF;
                }

                D_80135E36_menuTimer = 0;
                return arg;
            }
        }
    } else {
        if (D_80135D00_frameCount & 0x10) {
            Boxing_PrintText_80104BA4(&D_8012F094_pressStartText);
        }

        if (D_80135D8C_padPressed & (PAD_CIRCLE | PAD_CROSS | PAD_START)) {
            arg = 1;
            D_80135E36_menuTimer = 0;
            D_80135E34_menuCursor = 0;
            Boxing_PlaySE_80112038(3);
        }

        Boxing_DrawSprite_80101F00((u32 *)(D_80135D50_hudOt + 0xE), 8, 0xA0, 0x1A);
    }

    return arg;
}
