#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6B_DyingBlast_8013D9A8(Zako *arg0) {
    s16 pos[3];
    s32 ang;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    ang = (arg0->heading + (s32) (((D_800AE9D0_rand1 & 0xFFFF) >> 8) << 12) / 510 + 0xC00) % 0x1000;
    pos[0] = arg0->posX + ((func_8002FC40(ang) << 8) >> 12);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos[1] = arg0->posY - (((D_800AE9D0_rand1 & 0xFFFF) >> 9) + 0xFA);
    pos[2] = arg0->posZ + ((func_8002FB70(ang) << 8) >> 12);
    Effect_Spawn_80069918(0x102, pos);
    Obj_PlaySE_80055424(arg0, 0x6C);
    Obj_PlaySE_80055424(arg0, 0x4D);
}
