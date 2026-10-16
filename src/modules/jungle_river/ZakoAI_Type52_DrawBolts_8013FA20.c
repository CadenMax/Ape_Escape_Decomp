#include "ctx.h"
#include "game.h"

typedef struct Unk8013FA20 {
    s32 unk00; // 0x00
    s32 unk04; // 0x04
    s32 unk08; // 0x08
    s32 unk0C; // 0x0C
    s32 life;                           // frames left to draw, 0 = free
} Unk8013FA20;

extern Unk8013FA20 D_801431B0_type52Bolts[];
extern Game D_800EC410_game;

extern void Effect_DrawBolt_8006F2D4(Unk8013FA20 *, void *, u16);

void ZakoAI_Type52_DrawBolts_8013FA20(void) {
    s32 i;
    Unk8013FA20 *p;

    for (i = 11; i >= 0; i--) {
        p = &D_801431B0_type52Bolts[i];
        if (*(s32 *)((u8 *)p + 0x10) != 0) {
            *(s32 *)((u8 *)p + 0x10) = *(s32 *)((u8 *)p + 0x10) - 1;
            Effect_DrawBolt_8006F2D4(p, (void *)((u8 *)p + 8), D_800EC410_game.frame);
        }
    }
}
