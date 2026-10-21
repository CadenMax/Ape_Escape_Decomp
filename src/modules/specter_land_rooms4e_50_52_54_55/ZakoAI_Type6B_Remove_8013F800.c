#include "ctx.h"

extern s32 D_80144650_type6BDropCount;
extern void Mechanism_Signal_8005B8A0(s32, s32, s32);
extern void Zako_Kill_80051EB8(s32, s32);

void ZakoAI_Type6B_Remove_8013F800(s32 z) {
    s32 left;

    left = D_80144650_type6BDropCount - 1; // after the drop the count doubles as the number left
    D_80144650_type6BDropCount = left;

    if (left == 0) {
        Mechanism_Signal_8005B8A0(0xF, 0x1E, 0);
    }

    Zako_Kill_80051EB8(z, 1);
}
