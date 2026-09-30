#include "ctx.h"

extern void ZakoAI_Type3F_EffectPair_8013EC78(int arg0, s16 x, s16 y, s16 z, int w);

void ZakoAI_Type3F_SideEffectStep_8013ED10(int arg0, s16 arg1) {
    ZakoAI_Type3F_EffectPair_8013EC78(arg0, (s16) ((arg1 * 0x32) + 0x104), (s16) (0x1F4 - (arg1 * 0xA)), -0x14, 5);
}
