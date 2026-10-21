#include "ctx.h"
#include "room56boss.h"

extern Room56BossZap D_801451D8_zaps[16];
extern u8 D_801452D8_nextZap;

void SpecterLand_Room56Boss_ClearZaps_8013E4A8(void) {
    Room56BossZap *p;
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
