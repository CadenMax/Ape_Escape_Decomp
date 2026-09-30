#include "ctx.h"
#include "mini1_inline.h"

extern s16 D_800BCF7C;
extern s16 D_800BCE8E;
extern s16 D_800BCE8C;
extern s16 D_801783B8[][2];
extern s32 D_801781B0[];
extern s32 Ski_Atan2_8011DD7C(s32, s32);

void Ski_ApplyStickDeadzone_8011E304(s16 x, s16 y) {
    s16 d;
    s32 a;
    s32 k;
    s16 i;

    d = dist2d(x, y);
    a = (s16)Ski_Atan2_8011DD7C(x, y) >> 2;
    if (d < D_800BCF7C) {
        D_800BCE8E = 0;
        D_800BCE8C = 0;
    } else {
        k = a & 0xFF;
        i = k;
        if (a & 0x80) {
            i = 0x100 - k;
        }
        D_800BCE8C = ((x - D_801783B8[a][0]) * D_801781B0[i]) / 2048;
        D_800BCE8E = ((y - D_801783B8[a][1]) * D_801781B0[i]) / 2048;
    }
}
