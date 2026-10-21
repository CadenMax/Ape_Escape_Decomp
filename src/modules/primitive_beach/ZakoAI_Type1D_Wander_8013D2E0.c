#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s16 Zako_Wander_80055DE0(Zako *, s16, s32);
extern void Zako_WalkSnap_80055480(Zako *);

void ZakoAI_Type1D_Wander_8013D2E0(Zako *z) {
    u16 rnd;
    u16 vx;
    s32 vz;
    s32 nx;
    s32 nz;

    if (Zako_Wander_80055DE0(z, z->unkA8, 0x400) != 0) {
        z->state = 2;
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0x1F) == 0) {
        nx = z->velX;
        nz = z->velZ;
        z->velX = -nx;
        z->velZ = -nz;
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0x1F) == 0) {
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0x1F) == 0) {
        if (z->unkA8 == 0x14) {
            z->unkA8 = 0x23;
            z->velX = (u16)z->velX << 1;
            z->velZ = (u16)z->velZ << 1;
        } else {
            vx = z->velX;
            vz = z->velZ;
            z->unkA8 = 0x14;

            if (((s16)vx * (s16)vx) + (vz * vz) >= 0x1A) {
                z->velX = (s16)vx >> 1;
                z->velZ = (s16)(u16)z->velZ >> 1;
            }
        }
    }

    Zako_WalkSnap_80055480(z);
}
