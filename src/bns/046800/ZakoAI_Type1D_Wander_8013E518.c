#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s16 Zako_Wander_80055DE0(Zako *, s16, s32);
extern void Zako_WalkSnap_80055480(Zako *);

void ZakoAI_Type1D_Wander_8013E518(Zako *arg0) {
    s32 nx;
    s32 nz;
    s16 vx;

    if (Zako_Wander_80055DE0(arg0, arg0->unkA8, 0x400) != 0) {
        arg0->state = 2;
    }
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0) {
        nx = arg0->velX;
        nz = arg0->velZ;
        arg0->velX = -nx;
        arg0->velZ = -nz;
    }
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0) {
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
    }
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0) {
        if (arg0->unkA8 == 0x14) {
            arg0->unkA8 = 0x23;
            arg0->velX = (u16)arg0->velX * 2;
            arg0->velZ = (u16)arg0->velZ * 2;
        } else {
            vx = arg0->velX;
            arg0->unkA8 = 0x14;
            if ((vx * vx) + (arg0->velZ * arg0->velZ) >= 0x1A) {
                arg0->velX = vx >> 1;
                arg0->velZ = arg0->velZ >> 1;
            }
        }
    }
    Zako_WalkSnap_80055480(arg0);
}
