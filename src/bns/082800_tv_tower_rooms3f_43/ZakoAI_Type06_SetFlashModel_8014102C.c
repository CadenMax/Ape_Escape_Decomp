#include "ctx.h"

extern void Zako_SetTypeModel_80052058(s32, s32);

void ZakoAI_Type06_SetFlashModel_8014102C(s32 z, s32 flash) {
    if (flash != 0) {
        Zako_SetTypeModel_80052058(z, 0xC);
    } else {
        Zako_SetTypeModel_80052058(z, 6);
    }
}
