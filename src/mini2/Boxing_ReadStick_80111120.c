#include "ctx.h"
#include "mini2_inline.h"

extern s16 D_800BCF04;
extern s16 D_800BCE4A;
extern s16 D_800BCE48;
extern s16 D_80169238[][2];
extern s32 D_80169030[];
extern s32 Boxing_Atan2_80110B90(s32, s32);

void Boxing_ReadStick_80111120(s16 x, s16 y) {
    s16 d;
    s32 a;
    s32 k;
    s16 i;

    d = dist2d(x, y);
    a = (s16)Boxing_Atan2_80110B90(x, y) >> 2;
    if (d < D_800BCF04) {
        D_800BCE4A = 0;
        D_800BCE48 = 0;
    } else {
        k = a & 0xFF;
        i = k;
        if (a & 0x80) {
            i = 0x100 - k;
        }
        D_800BCE48 = ((x - D_80169238[a][0]) * D_80169030[i]) / 2048;
        D_800BCE4A = ((y - D_80169238[a][1]) * D_80169030[i]) / 2048;
    }
}
