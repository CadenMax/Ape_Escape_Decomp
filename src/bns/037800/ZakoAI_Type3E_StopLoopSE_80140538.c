#include "ctx.h"

typedef struct Unk80140538 {
    s8 unk00[0x7C];
    s8 unk7C;
} Unk80140538;

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type3E_StopLoopSE_80140538(Unk80140538 *arg0) {
    Sound_FreeLoopSlot_800881F8(arg0->unk7C);
}
