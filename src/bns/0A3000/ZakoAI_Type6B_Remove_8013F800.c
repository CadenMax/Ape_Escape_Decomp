#include "ctx.h"

extern s32 D_80144650_type6BDropCount;
extern void Gimmick_Signal_8005B8A0(s32, s32, s32);
extern void Zako_Kill_80051EB8(s32, s32);

void ZakoAI_Type6B_Remove_8013F800(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80144650_type6BDropCount - 1;
    D_80144650_type6BDropCount = temp_v0;
    if (temp_v0 == 0) {
        Gimmick_Signal_8005B8A0(0xF, 0x1E, 0);
    }
    Zako_Kill_80051EB8(arg0, 1);
}
