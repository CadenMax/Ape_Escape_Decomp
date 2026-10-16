#include "ctx.h"

extern void Mechanism_Signal_8005B8A0(s32 arg0, s32 arg1, s32 arg2);

void ZakoAI_Type56_SignalDefeated_8013E864(void) {
    Mechanism_Signal_8005B8A0(11, 1, 0);
}
