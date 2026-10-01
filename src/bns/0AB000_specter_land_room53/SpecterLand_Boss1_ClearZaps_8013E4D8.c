#include "ctx.h"
#include "specterboss1.h"

extern Boss1Zap D_80140AB8_zaps[16];
extern u8 D_80140CF8_nextZap;

void SpecterLand_Boss1_ClearZaps_8013E4D8(void) {
    s32 i;
    Boss1Zap *p;

    i = 15;
    p = D_80140AB8_zaps;
    for (; i >= 0; i--) {
        p->count = 0;
        p++;
    }
    D_80140CF8_nextZap = 0;
}
