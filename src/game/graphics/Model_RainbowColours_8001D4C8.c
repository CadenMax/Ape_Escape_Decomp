#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 sy;                             // projected screen y
    s16 unk4;
    s16 unk6;
} Unk8001D4C8;

extern s32 D_800EA120_vertWork[];
extern Game D_800EC410_game;
extern s32 D_800AE940_rainbowColours[];

void Model_RainbowColours_8001D4C8(Unk8001D4C8 *vtx, s32 count) {
    s32 i;
    s32 *dst;
    s32 base;
    s32 v;

    dst = D_800EA120_vertWork;
    base = D_800EC410_game.frame;

    for (i = 0; i < count; i++) {
        v = base + vtx->sy;
        vtx++;
        v = v % 20;
        *dst = D_800AE940_rainbowColours[v];
        dst++;
    }
}
