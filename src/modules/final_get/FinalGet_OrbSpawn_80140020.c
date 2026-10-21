#include "ctx.h"
#include "finalget.h"

extern FinalGetOrb D_80142940_orbs[4];
extern u16 D_800AE9D0_rand1;

extern void Sound_PlaySE_800878D0(s32 arg0);

s32 FinalGet_OrbSpawn_80140020(void) {
    FinalGetOrb *orb;
    s32 i;
    u8 flag;

    i = 3;
    orb = D_80142940_orbs;
    flag = 1;

    for (; i >= 0; i--, orb++) {
        if (orb->state == 0) {
            orb->state = flag;
            orb->timer = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            orb->angB = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            orb->dAngB = ((D_800AE9D0_rand1 >> 2) & 0xC0) - 0x60;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            orb->angA = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            orb->shape = 0;
            Sound_PlaySE_800878D0(0x8E);
            return 0;
        }
    }

    return 1;
}
