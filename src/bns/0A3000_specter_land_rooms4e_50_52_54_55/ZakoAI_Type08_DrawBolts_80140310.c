#include "ctx.h"

typedef struct {
    SVECTOR start;
    SVECTOR end;
    s32 timer;
} Entry;

extern Entry D_80144AD0_type08Bolts[6];
extern struct {
    u16 frame;
} D_800EC410_game;
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);

void ZakoAI_Type08_DrawBolts_80140310(void)
{
    s32 i;
    Entry *entry;

    for (i = 5; i >= 0; i--) {
        entry = (Entry *)((u8 *)D_80144AD0_type08Bolts + i * sizeof(Entry));
        if (entry->timer != 0) {
            entry->timer--;
            Effect_DrawBolt_8006F2D4(&entry->start, &entry->end, D_800EC410_game.frame);
        }
    }
}
