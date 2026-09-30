#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u8 D_8013F1C0_type0BRingFx[];

extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, s32, s32, s32);

void ZakoAI_Type0B_EmitBehind_8013D000(Zako *arg0) {
    SVECTOR sp18;
    u16 temp;

    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (((temp >> 8) & 0x3F) == 0) {
        sp18.vx = arg0->posX - ((arg0->dir.vx * 25) >> 9);
        sp18.vy = arg0->posY;
        sp18.vz = arg0->posZ - ((arg0->dir.vz * 25) >> 9);
        Effect_SpawnRings_800702E4(&sp18, D_8013F1C0_type0BRingFx, 1, 0, 0);
    }
}
