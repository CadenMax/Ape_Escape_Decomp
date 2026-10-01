#include "ctx.h"
#include "specterboss2.h"

extern Boss2Beam D_801452E0_beams[];

void SpecterLand_Boss2_ClearBeams_8013E7F8(void) {
    Boss2Beam *p;
    s32 i;

    i = 3;
    p = D_801452E0_beams;
    do {
        p->state = 0;
        p++;
    } while (--i >= 0);
}
