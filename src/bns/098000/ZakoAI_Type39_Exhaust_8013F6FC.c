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

void ZakoAI_Type39_Exhaust_8013F6FC(Zako *arg0) {
    Vec3s sp;
    s32 temp_a0;

    sp.x = arg0->posX - ((s32) (arg0->dir.vx * 0x7D) >> 0xB);
    sp.y = arg0->posY - 0xC8;
    temp_a0 = D_800EC410_game.frame & 3;
    sp.z = arg0->posZ - ((s32) (arg0->dir.vz * 0x7D) >> 0xB);
    if (temp_a0 == 0) {
        Effect_SpawnFrom_8006974C(0xC8, &sp, &D_801409FC_fxScripts, 0);
    } else if (temp_a0 == 2) {
        Effect_SpawnFrom_8006974C(0xC9, &sp, &D_801409FC_fxScripts, 0);
    }
}
