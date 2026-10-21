#include "ctx.h"
#include "room53boss.h"

extern Room53BossZap D_80140AB8_zaps[16];
extern u8 D_80140CF8_nextZap;

void SpecterLand_Room53Boss_ClearZaps_8013E4D8(void) {
    s32 i;
    Room53BossZap *p;

    i = 15;
    p = D_80140AB8_zaps;

    for (; i >= 0; i--) {
        p->count = 0;
        p++;
    }

    D_80140CF8_nextZap = 0;
}
