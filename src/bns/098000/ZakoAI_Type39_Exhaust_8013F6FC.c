#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410_game;
extern s32 D_801409FC_fxScripts;

extern void Effect_SpawnFrom_8006974C(s32 arg0, Vec3s *arg1, s32 *arg2, s32 arg3);

void ZakoAI_Type39_Exhaust_8013F6FC(Zako *z) {
    Vec3s pos;
    s32 phase;

    pos.x = z->posX - ((s32) (z->dir.vx * 0x7D) >> 0xB);
    pos.y = z->posY - 0xC8;
    phase = D_800EC410_game.frame & 3;
    pos.z = z->posZ - ((s32) (z->dir.vz * 0x7D) >> 0xB);
    if (phase == 0) {
        Effect_SpawnFrom_8006974C(0xC8, &pos, &D_801409FC_fxScripts, 0);
    } else if (phase == 2) {
        Effect_SpawnFrom_8006974C(0xC9, &pos, &D_801409FC_fxScripts, 0);
    }
}
