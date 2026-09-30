#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Pos8013E560 {
    s16 x;
    s16 y;
    s16 z;
} Pos8013E560;

extern Game D_800EC410_game;
extern u8 D_801426C0_dustPuffFx[];

extern s32 Zako_SeesPlayer_800567D8(void *, s32, s32, s32);
extern s32 Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);

void ZakoAI_Type4E_Blow_8013E560(Zako *arg0) {
    Pos8013E560 pos;
    s32 vx;
    s32 vz;

    if ((arg0->unkA8 != 0) || (Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x400) != 0)) {
        vx = arg0->dir.vx;
        vz = arg0->dir.vz;
        pos.x = (u16)arg0->posX + ((vx * 15) >> 10);
        pos.y = (u16)arg0->posY - 0x2C6;
        pos.z = (u16)arg0->posZ + ((vz * 15) >> 10);
        if (D_800EC410_game.room == 9) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_801426C0_dustPuffFx, 0);
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_801426C0_dustPuffFx, 0);
        } else {
            Effect_SpawnFrom_8006974C(0xC8, &pos, D_801426C0_dustPuffFx, 0);
            Effect_SpawnFrom_8006974C(0xC8, &pos, D_801426C0_dustPuffFx, 0);
        }
        if (arg0->loopSE == -1) {
            arg0->loopSE = Sound_AddLoopEntry_8008850C(0x7065, 0x1000, &arg0->posX);
            arg0->unkA8 = 0x78;
        }
    }
}
