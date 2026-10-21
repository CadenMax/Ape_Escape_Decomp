#include "ctx.h"

typedef struct Unk801431B0 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 life;                           // frames left to draw, 0 = free
} Unk801431B0;

extern Unk801431B0 D_801431B0_type52Bolts[];
extern void ZakoAI_Type52_DrawBolts_8013FA20(void);
extern void Zako_AddFrameHook_800575A8(void *);

void ZakoAI_Type52_ClearBolts_8013F904(void) {
    s32 i;

    for (i = 11; i >= 0; i--) {
        D_801431B0_type52Bolts[i].life = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type52_DrawBolts_8013FA20);
}
