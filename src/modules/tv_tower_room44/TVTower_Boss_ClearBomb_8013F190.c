#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossBomb D_80144598_bomb[1];

TVBossBomb *TVTower_Boss_ClearBomb_8013F190(void)
{
    TVBossBomb *entry = D_80144598_bomb;
    s32 i;

    for (i = 0; i < 1; i++, entry++) {
        entry->state = 0;
    }

    return entry;
}
