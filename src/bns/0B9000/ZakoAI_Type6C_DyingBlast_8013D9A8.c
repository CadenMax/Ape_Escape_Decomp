#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6C_DyingBlast_8013D9A8(Zako *arg0) {
    s16 sp10[3];
    s32 angle;
    s32 delta;
    s32 base;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    delta = (((s32) (D_800AE9D0_rand1 >> 8)) << 12) / 510;
    base = arg0->heading + delta;
    angle = (base + 0xC00) % 0x1000;
    sp10[0] = arg0->posX + ((func_8002FC40(angle) << 8) >> 12);
    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    sp10[1] = arg0->posY - ((D_800AE9D0_rand1 >> 9) + 0xFA);
    sp10[2] = arg0->posZ + ((func_8002FB70(angle) << 8) >> 12);
    Effect_Spawn_80069918(0x102, sp10);
    Obj_PlaySE_80055424(arg0, 0x6C);
    Obj_PlaySE_80055424(arg0, 0x4D);
}
