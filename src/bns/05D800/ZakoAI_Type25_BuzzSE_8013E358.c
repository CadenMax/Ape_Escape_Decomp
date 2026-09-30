#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type25_BuzzSE_8013E358(Zako *arg0) {
    if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x800) != 0) {
        if ((D_800EC410_game.frame & 3) == 0) {
            Obj_PlaySE_80055424(arg0, 0x12);
        }
    }
}
