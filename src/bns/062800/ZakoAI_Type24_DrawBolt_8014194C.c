#include "ctx.h"
#include "zako.h"
#include "game.h"

extern void Effect_DrawBolt_8006F2D4(void *, void *, u16);
extern u8 D_80145D48_pylonStrikePoints[];
extern Game D_800EC410_game;

void ZakoAI_Type24_DrawBolt_8014194C(Zako *arg0) {
    s32 idx;

    idx = arg0->unk8F * 16;
    Effect_DrawBolt_8006F2D4(&D_80145D48_pylonStrikePoints[idx], &D_80145D48_pylonStrikePoints[idx - 8], D_800EC410_game.frame);
}
