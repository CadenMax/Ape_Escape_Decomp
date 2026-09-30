#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 count;
    s16 pad;
    s16 start;
} Group;

typedef struct {
    s32 unk0;
    s32 (*fn)(SpawnEntry *);
    Group *grp;
} Entry;

extern Game D_800EC410;
extern Entry *D_800AF948[];

s32 Gimmicks_UpdateRoom_8005B6AC(void) {
    Entry *tbl;
    Group *grp;
    s32 i, j;

    tbl = D_800AF948[D_800EC410.room];
    if (tbl == 0)
        return 0;
    D_800EC410.floorIgnoreObj = -1;
    for (i = 0; tbl[i].fn != 0; i++) {
        if (tbl[i].grp == 0) {
            tbl[i].fn(0);
        } else if (!(D_800EC410.freezeFlags & 8)) {
            grp = tbl[i].grp;
            for (j = 0; j < grp->count; j++)
                tbl[i].fn(&D_800EC410.spawnEntries[grp->start + j]);
        }
    }
    return 0;
}
