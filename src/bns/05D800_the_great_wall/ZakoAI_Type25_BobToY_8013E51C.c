#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 func_8002FB70(s32);
extern void ZakoAI_Type25_Accelerate_8013E46C(s16*, s16*, s32, s32, s32);

void ZakoAI_Type25_BobToY_8013E51C(Zako* self, s32 targetY) {
    s32 bob;

    bob = (func_8002FB70((s32) ((D_800EC410_game.frame % 60) * 4096 / 60)) * 50) >> 12;
    ZakoAI_Type25_Accelerate_8013E46C(&self->unkA8, &self->velY, targetY - self->posY + bob, 0x14, 4);
}
