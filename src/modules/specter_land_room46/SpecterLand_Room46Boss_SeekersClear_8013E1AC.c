#include "ctx.h"
#include "room46boss.h"

extern Room46BossSeeker D_80141D20_seekers[8];

void SpecterLand_Room46Boss_SeekersClear_8013E1AC(void) {
    s32 i;
    Room46BossSeeker *p;

    i = 7;
    p = D_80141D20_seekers;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
