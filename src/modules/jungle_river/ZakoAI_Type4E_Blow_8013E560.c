#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Pos8013E560 {
    s16 x;
    s16 y;
    s16 z;
} Pos8013E560;

extern Game D_800EC410_game;
extern u8 D_801426C0_effectSpawnParams[];

extern s32 Zako_SeesPlayer_800567D8(void *, s32, s32, s32);
extern s32 Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);

void ZakoAI_Type4E_Blow_8013E560(Zako *z) {
    Pos8013E560 pos;
    s32 vx;
    s32 vz;

    if ((z->unkA8 != 0) || (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x400) != 0)) {
        vx = z->dir.vx;
        vz = z->dir.vz;
        pos.x = (u16)z->posX + ((vx * 15) >> 10);
        pos.y = (u16)z->posY - 0x2C6;
        pos.z = (u16)z->posZ + ((vz * 15) >> 10);

        if (D_800EC410_game.room == 9) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_801426C0_effectSpawnParams, 0);
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_801426C0_effectSpawnParams, 0);
        } else {
            Effect_SpawnFrom_8006974C(0xC8, &pos, D_801426C0_effectSpawnParams, 0);
            Effect_SpawnFrom_8006974C(0xC8, &pos, D_801426C0_effectSpawnParams, 0);
        }

        if (z->loopSE == -1) {
            z->loopSE = Sound_AddLoopEntry_8008850C(0x7065, 0x1000, &z->posX);
            z->unkA8 = 0x78;
        }
    }
}
