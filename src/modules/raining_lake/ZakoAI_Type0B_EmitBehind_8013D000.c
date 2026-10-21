#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u8 D_8013F1C0_type0BRingEffect[];

extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, s32, s32, s32);

void ZakoAI_Type0B_EmitBehind_8013D000(Zako *z) {
    SVECTOR pos;
    u16 temp;

    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;

    if (((temp >> 8) & 0x3F) == 0) {
        pos.vx = z->posX - ((z->dir.vx * 25) >> 9);
        pos.vy = z->posY;
        pos.vz = z->posZ - ((z->dir.vz * 25) >> 9);
        Effect_SpawnRings_800702E4(&pos, D_8013F1C0_type0BRingEffect, 1, 0, 0);
    }
}
