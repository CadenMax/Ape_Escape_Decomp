#include "ctx.h"

typedef struct Unk80140538 {
    s8 unk00[0x7C];
    s8 loopSE;                          // looping sound slot (Zako +0x7C)
} Unk80140538;

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type3E_StopLoopSE_80140538(Unk80140538 *z) {
    Sound_FreeLoopSlot_800881F8(z->loopSE);
}
