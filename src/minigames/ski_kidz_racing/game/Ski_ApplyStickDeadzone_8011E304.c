#include "ctx.h"
#include "mini1_inline.h"

extern s16 D_801404B4_deadzoneInner;
extern s16 D_801403C6_stickY;
extern s16 D_801403C4_stickX;
extern s16 D_801783B8_deadzoneEdge[][2];
extern s32 D_801781B0_deadzoneScale[];
extern s32 Ski_Atan2_8011DD7C(s32, s32);

void Ski_ApplyStickDeadzone_8011E304(s16 x, s16 y) {
    s16 d;
    s32 a;
    s32 k;
    s16 i;

    d = dist2d(x, y);
    a = (s16)Ski_Atan2_8011DD7C(x, y) >> 2;

    if (d < D_801404B4_deadzoneInner) {
        D_801403C6_stickY = 0;
        D_801403C4_stickX = 0;
    } else {
        k = a & 0xFF;
        i = k;

        if (a & 0x80) {
            i = 0x100 - k;
        }

        D_801403C4_stickX = ((x - D_801783B8_deadzoneEdge[a][0]) * D_801781B0_deadzoneScale[i]) / 2048;
        D_801403C6_stickY = ((y - D_801783B8_deadzoneEdge[a][1]) * D_801781B0_deadzoneScale[i]) / 2048;
    }
}
