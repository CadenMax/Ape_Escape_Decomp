#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, s16 *);

void ZakoAI_Type3F_DamageSmoke_8013F058(Zako *actor, s32 arg1) {
    s16 pos[3];
    s32 angle;
    u16 r;

    if (arg1 != 0) {
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        angle = (actor->heading + (((s32) (r >> 8) << 12) / 1020) + 0x600) % 0x1000;
    } else {
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        angle = (actor->heading + (((s32) (r >> 8) << 12) / 510) + 0xC00) % 0x1000;
    }

    pos[0] = actor->posX + ((func_8002FC40(angle) * 256) >> 12);
    r = *(u16 *) ((u8 *) &D_800AE9D0_rand1 + 2) * 5 + 1;
    *(u16 *) ((u8 *) &D_800AE9D0_rand1 + 2) = r;
    pos[1] = actor->posY - (r >> 8) - 0xC8;
    pos[2] = actor->posZ + ((func_8002FB70(angle) * 256) >> 12);
    Effect_Spawn_80069918(7, pos);
}
