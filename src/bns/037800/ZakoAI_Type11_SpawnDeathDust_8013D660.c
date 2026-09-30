#include "ctx.h"
#include "zako.h"
#include "game.h"

extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 D_801426C0_dustPuffFx[];
extern u8 D_801426CC_type11DeathChunks[];
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);

s32 ZakoAI_Type11_SpawnDeathDust_8013D660(Zako *obj, s32 arg1) {
    SVECTOR v;
    s32 i;
    u16 t;

    for (i = 4; i != 0; i--) {
        t = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = t;
        v.vx = (s16)obj->posX + ((s32)((t >> 8) - 0x80) / 2);
        v.vy = (s16)obj->posY;
        t = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = t;
        v.vz = (s16)obj->posZ + ((s32)((t >> 8) - 0x80) / 2);
        Effect_SpawnFrom_8006974C(0xCA, &v, D_801426C0_dustPuffFx, 0);
    }
    if (arg1 != 0 && !(D_800EC410_game.frame & 1)) {
        v.vx = obj->posX;
        v.vy = obj->posY;
        v.vz = obj->posZ;
        Effect_SpawnChunks_80070310(&v, D_801426CC_type11DeathChunks);
    }
}
