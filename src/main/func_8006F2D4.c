#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern u8 D_800B1C70[];

void func_8006F430(Vec8 *arg0, s32 arg1, u8 *arg2, s32 arg3);

// // Builds a 17-point jittered line between two points and draws it with func_8006F430. Used by stage modules.
void func_8006F2D4(Vec8 *arg0, Vec8 *arg1, u16 arg2) {
    Vec8 sp[17];
    Vec8 *p;
    s32 i;
    s32 n;
    s32 r;

    p = sp;
    sp[0] = *arg0;
    for (i = 16, n = 16; i >= 0; i--) {
        p->vx = ((arg0->vx * i) + (arg1->vx * (n - i))) / 16;
        p->vy = ((arg0->vy * i) + (arg1->vy * (n - i))) / 16;
        p->vz = ((arg0->vz * i) + (arg1->vz * (n - i))) / 16;
        if (i >= 2) {
            r = arg2 * 5 + 1;
            arg2 = r;
            p->vy += (s8)((u16)r >> 8) / 2;
        }
        p++;
    }
    func_8006F430(sp, 16, D_800B1C70, 16);
}
