#include "ctx.h"
#include "room56boss.h"

extern Room56BossBeam D_801452E0_beams[];

void SpecterLand_Room56Boss_ClearBeams_8013E7F8(void) {
    Room56BossBeam *p;
    s32 i;

    i = 3;
    p = D_801452E0_beams;
    do {
        p->state = 0;
        p++;
    } while (--i >= 0);
}
