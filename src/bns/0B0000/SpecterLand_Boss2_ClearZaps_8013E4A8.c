#include "ctx.h"
#include "specterboss2.h"

extern Boss2Zap D_801451D8_zaps[16];
extern u8 D_801452D8_nextZap;

void SpecterLand_Boss2_ClearZaps_8013E4A8(void) {
    Boss2Zap *p;
    s32 i;

    i = 15;
    p = D_801451D8_zaps;
    do {
        p->count = 0;
        i--;
        p++;
    } while (i >= 0);
    D_801452D8_nextZap = 0;
}
