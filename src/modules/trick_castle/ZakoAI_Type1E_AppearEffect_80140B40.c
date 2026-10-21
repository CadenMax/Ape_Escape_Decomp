#include "ctx.h"
#include "zako.h"
#include "game.h"

extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 D_801449E4_appearChunks;

extern void memset(void *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void TrickCastle_AddEffect_8013D54C(s32, s32, SVECTOR *, SVECTOR *, s32);
extern void Effect_GroundImpact_8006B5D0(s32, s32, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);

void ZakoAI_Type1E_AppearEffect_80140B40(Zako *z) {
    SVECTOR pos;
    SVECTOR tmp;
    u16 rnd;

    memset(&tmp, 0, 8);
    tmp.vx = z->posX;
    tmp.vy = z->posY;
    rnd = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = rnd;
    tmp.vz = z->posZ;
    pos = tmp;

    if (((rnd >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(z, 0x5B);
        TrickCastle_AddEffect_8013D54C(2, z->slot, &pos, &pos, 0);
    }

    if (D_800EC410_game.frame % 10 == 0) {
        Effect_GroundImpact_8006B5D0(pos.vx, pos.vy, pos.vz);
        Effect_SpawnChunks_80070310(&pos, &D_801449E4_appearChunks);
    }
}
