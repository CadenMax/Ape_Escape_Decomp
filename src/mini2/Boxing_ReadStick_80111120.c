#include "ctx.h"
#include "mini2_inline.h"

extern s16 D_800BCF04_deadzoneInner;
extern s16 D_800BCE4A_stickY;
extern s16 D_800BCE48_stickX;
extern s16 D_80169238_deadzoneRing[][2];
extern s32 D_80169030_deadzoneScale[];
extern s32 Boxing_Atan2_80110B90(s32, s32);

void Boxing_ReadStick_80111120(s16 x, s16 y) {
    s16 d;
    s32 a;
    s32 k;
    s16 i;

    d = dist2d(x, y);
    a = (s16)Boxing_Atan2_80110B90(x, y) >> 2;
    if (d < D_800BCF04_deadzoneInner) {
        D_800BCE4A_stickY = 0;
        D_800BCE48_stickX = 0;
    } else {
        k = a & 0xFF;
        i = k;
        if (a & 0x80) {
            i = 0x100 - k;
        }
        D_800BCE48_stickX = ((x - D_80169238_deadzoneRing[a][0]) * D_80169030_deadzoneScale[i]) / 2048;
        D_800BCE4A_stickY = ((y - D_80169238_deadzoneRing[a][1]) * D_80169030_deadzoneScale[i]) / 2048;
    }
}
