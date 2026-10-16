#include "ctx.h"

extern void Mechanism_Signal_8005B8A0(s32 arg0, s32 arg1, s32 arg2);

void ZakoAI_Type39_SignalFightEnd_8013E7A0(void) {
    Mechanism_Signal_8005B8A0(6, 0, 0);
}
