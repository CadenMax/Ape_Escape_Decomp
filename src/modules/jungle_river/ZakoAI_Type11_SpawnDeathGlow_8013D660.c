#include "ctx.h"
#include "zako.h"
#include "game.h"

extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 D_801426C0_effectSpawnParams[];
extern u8 D_801426CC_type11DeathChunks[];
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);

s32 ZakoAI_Type11_SpawnDeathGlow_8013D660(Zako *obj, s32 chunks) {
    SVECTOR pos;
    s32 i;
    u16 r;

    for (i = 4; i != 0; i--) {
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos.vx = (s16)obj->posX + ((s32)((r >> 8) - 0x80) / 2);
        pos.vy = (s16)obj->posY;
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos.vz = (s16)obj->posZ + ((s32)((r >> 8) - 0x80) / 2);
        Effect_SpawnFrom_8006974C(0xCA, &pos, D_801426C0_effectSpawnParams, 0);
    }

    if (chunks != 0 && !(D_800EC410_game.frame & 1)) {
        pos.vx = obj->posX;
        pos.vy = obj->posY;
        pos.vz = obj->posZ;
        Effect_SpawnChunks_80070310(&pos, D_801426CC_type11DeathChunks);
    }
}
