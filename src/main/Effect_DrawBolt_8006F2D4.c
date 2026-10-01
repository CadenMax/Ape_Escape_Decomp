#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u8 D_800B1C70_boltStripTex[];

void Effect_DrawStrip_8006F430(Vec8 *arg0, s32 arg1, u8 *arg2, s32 arg3);

// Electric bolt: 17 points between two positions with random vertical jitter, drawn with Effect_DrawStrip_8006F430 (texture D_800B1C70_boltStripTex). Shock fences, zap barriers and zako beams.
void Effect_DrawBolt_8006F2D4(Vec8 *from, Vec8 *to, u16 seed) {
    Vec8 pts[17];
    Vec8 *p;
    s32 i;
    s32 n;
    s32 r;

    p = pts;
    pts[0] = *from;
    for (i = 16, n = 16; i >= 0; i--) {
        p->vx = ((from->vx * i) + (to->vx * (n - i))) / 16;
        p->vy = ((from->vy * i) + (to->vy * (n - i))) / 16;
        p->vz = ((from->vz * i) + (to->vz * (n - i))) / 16;
        if (i >= 2) {
            r = seed * 5 + 1;
            seed = r;
            p->vy += (s8)((u16)r >> 8) / 2;
        }
        p++;
    }
    Effect_DrawStrip_8006F430(pts, 16, D_800B1C70_boltStripTex, 16);
}
