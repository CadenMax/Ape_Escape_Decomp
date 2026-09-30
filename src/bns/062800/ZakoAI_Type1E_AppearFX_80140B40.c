#include "ctx.h"
#include "zako.h"
#include "game.h"

extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 D_801449E4_appearChunks;

extern void func_800A3820(void *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void TrickCastle_AddFx_8013D54C(s32, s32, SVECTOR *, SVECTOR *, s32);
extern void Effect_GroundImpact_8006B5D0(s32, s32, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);

void ZakoAI_Type1E_AppearFX_80140B40(Zako *arg0) {
    SVECTOR sp18;
    SVECTOR sp20;
    u16 temp;

    func_800A3820(&sp20, 0, 8);
    sp20.vx = arg0->posX;
    sp20.vy = arg0->posY;
    temp = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = temp;
    sp20.vz = arg0->posZ;
    sp18 = sp20;
    if (((temp >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
        TrickCastle_AddFx_8013D54C(2, arg0->slot, &sp18, &sp18, 0);
    }
    if (D_800EC410_game.frame % 10 == 0) {
        Effect_GroundImpact_8006B5D0(sp18.vx, sp18.vy, sp18.vz);
        Effect_SpawnChunks_80070310(&sp18, &D_801449E4_appearChunks);
    }
}
