#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossSeeker D_80141D20_seekers[8];

void SpecterLand_BossSeekersClear_8013E1AC(void) {
    s32 i;
    B1BossSeeker *p;

    i = 7;
    p = D_80141D20_seekers;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
