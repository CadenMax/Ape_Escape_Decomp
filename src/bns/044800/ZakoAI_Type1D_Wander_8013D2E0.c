#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s16 Zako_Wander_80055DE0(Zako *, s16, s32);
extern void Zako_WalkSnap_80055480(Zako *);

void ZakoAI_Type1D_Wander_8013D2E0(Zako *arg0) {
    u16 temp;
    u16 vx;
    s32 vz;
    s32 nx;
    s32 nz;

    if (Zako_Wander_80055DE0(arg0, arg0->unkA8, 0x400) != 0) {
        arg0->state = 2;
    }
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (((temp >> 8) & 0x1F) == 0) {
        nx = arg0->velX;
        nz = arg0->velZ;
        arg0->velX = -nx;
        arg0->velZ = -nz;
    }
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (((temp >> 8) & 0x1F) == 0) {
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
    }
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (((temp >> 8) & 0x1F) == 0) {
        if (arg0->unkA8 == 0x14) {
            arg0->unkA8 = 0x23;
            arg0->velX = (u16)arg0->velX << 1;
            arg0->velZ = (u16)arg0->velZ << 1;
        } else {
            vx = arg0->velX;
            vz = arg0->velZ;
            arg0->unkA8 = 0x14;
            if (((s16)vx * (s16)vx) + (vz * vz) >= 0x1A) {
                arg0->velX = (s16)vx >> 1;
                arg0->velZ = (s16)(u16)arg0->velZ >> 1;
            }
        }
    }
    Zako_WalkSnap_80055480(arg0);
}
