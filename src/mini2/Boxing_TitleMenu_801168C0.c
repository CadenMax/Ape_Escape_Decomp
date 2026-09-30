#include "ctx.h"
#include "mini2_inline.h"

extern u16 *D_8012EDE4[];
extern s32 D_800BCE00;
extern s16 D_800BCDFC;
extern MenuTxt D_8012F094;
extern void Boxing_ApplySoundMode_8011218C(void);
extern void Boxing_DrawSprite_80101F00(u8 *, s32, s32, s32);

s16 Boxing_TitleMenu_801168C0(s16 arg) {
    u16 *tbl;
    s32 x;

    if (arg != 0) {
        tbl = D_8012EDE4[arg - 1];
        if (menu_step(tbl, 1)) {
            if ((u16)D_800BCF30 < tbl[0]) {
                x = ((s32 *)tbl)[D_800BCF30 + *(s32 *)tbl + 1];
                if (x >= -0x10) {
                    return x;
                }
                if ((x & 0xFFFFF000) == 0xFFFFF000) {
                    D_800BCE00 ^= 1 << x;
                    Boxing_ApplySoundMode_8011218C();
                } else {
                    arg = x & 0xFF;
                    D_800BCF30 = (x >> 8) & 0xFF;
                }
                D_800BCF32 = 0;
                return arg;
            }
        }
    } else {
        if (D_800BCDFC & 0x10) {
            Boxing_PrintText_80104BA4(&D_8012F094);
        }
        if (D_800BCE88 & 0x860) {
            arg = 1;
            D_800BCF32 = 0;
            D_800BCF30 = 0;
            Boxing_PlaySE_80112038(3);
        }
        Boxing_DrawSprite_80101F00(D_800BCE4C + 0x38, 8, 0xA0, 0x1A);
    }
    return arg;
}
