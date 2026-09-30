#include "ctx.h"

extern void Zako_LoadModel_80052058(s32, s32);

void ZakoAI_Type06_SetFlashModel_8014102C(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        Zako_LoadModel_80052058(arg0, 0xC);
    } else {
        Zako_LoadModel_80052058(arg0, 6);
    }
}
