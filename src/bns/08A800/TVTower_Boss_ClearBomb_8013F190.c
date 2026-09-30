#include "ctx.h"

typedef struct {
    u8 pad[0x80];
    u8 active;
    u8 pad81[3];
} Entry;

extern Entry D_80144598_bomb[1];

Entry *TVTower_Boss_ClearBomb_8013F190(void)
{
    Entry *entry = D_80144598_bomb;
    s32 i;

    for (i = 0; i < 1; i++, entry++) {
        entry->active = 0;
    }
    return entry;
}
