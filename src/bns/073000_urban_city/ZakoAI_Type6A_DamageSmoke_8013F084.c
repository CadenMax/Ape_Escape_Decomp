#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern s32 func_8002FC40(s32 angle);
extern s32 func_8002FB70(s32 angle);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *pos);

void ZakoAI_Type6A_DamageSmoke_8013F084(Zako *z) {
    SVECTOR pos;
    s32 angle;
    s32 t;
    u16 r;

    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;
    t = z->heading + (((r >> 8) << 12) / 510);
    angle = (t + 0xC00) % 0x1000;

    pos.vx = z->posX + ((func_8002FC40(angle) * 0x100) >> 12);
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    pos.vy = z->posY - (D_800AE9D2_rand2 >> 9) - 0xC8;
    pos.vz = z->posZ + ((func_8002FB70(angle) * 0x100) >> 12);
    Effect_SpawnSmoke_8006D5A8(&pos);
}
