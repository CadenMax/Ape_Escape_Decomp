#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s16 Zako_Wander_80055DE0(Zako *, s16, s32);
extern void Zako_WalkSnap_80055480(Zako *);

void ZakoAI_Type1D_Wander_8013E518(Zako *z) {
    s32 nx;
    s32 nz;
    s16 vx;

    if (Zako_Wander_80055DE0(z, z->unkA8, 0x400) != 0) {
        z->state = 2;
    }

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0) {
        nx = z->velX;
        nz = z->velZ;
        z->velX = -nx;
        z->velZ = -nz;
    }

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0) {
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
    }

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0) {
        if (z->unkA8 == 0x14) {
            z->unkA8 = 0x23;
            z->velX = (u16)z->velX * 2;
            z->velZ = (u16)z->velZ * 2;
        } else {
            vx = z->velX;
            z->unkA8 = 0x14;

            if ((vx * vx) + (z->velZ * z->velZ) >= 0x1A) {
                z->velX = vx >> 1;
                z->velZ = z->velZ >> 1;
            }
        }
    }

    Zako_WalkSnap_80055480(z);
}
