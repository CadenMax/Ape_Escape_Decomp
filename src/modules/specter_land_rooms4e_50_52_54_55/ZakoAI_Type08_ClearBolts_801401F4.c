#include "ctx.h"

typedef struct Unk80144AD0 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 timer;                          // frames left to draw, 0 = free slot
} Unk80144AD0;

extern Unk80144AD0 D_80144AD0_type08Bolts[];

extern void ZakoAI_Type08_DrawBolts_80140310(void);
extern void Zako_AddFrameHook_800575A8(void (*func)(void));

void ZakoAI_Type08_ClearBolts_801401F4(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        D_80144AD0_type08Bolts[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type08_DrawBolts_80140310);
}
