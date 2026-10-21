#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 count;
    s16 pad;
    s16 first;                          // MechanismGroup.first
} Group;

typedef struct {
    s32 init;                           // handler run at room start
    s32 (*fn)(Mechanism *);
    Group *grp;
} Entry;

extern Game D_800EC410_game;
extern Entry *D_800AF948_mechanismTables[];

s32 Mechanisms_UpdateRoom_8005B6AC(void) {
    Entry *tbl;
    Group *grp;
    s32 i, j;

    tbl = D_800AF948_mechanismTables[D_800EC410_game.room];
    if (tbl == 0)
        return 0;
    D_800EC410_game.floorIgnoreObj = -1;

    for (i = 0; tbl[i].fn != 0; i++) {
        if (tbl[i].grp == 0) {
            tbl[i].fn(0);
        } else if (!(D_800EC410_game.freezeFlags & 8)) {
            grp = tbl[i].grp;
            for (j = 0; j < grp->count; j++)
                tbl[i].fn(&D_800EC410_game.mechanisms[grp->first + j]);
        }
    }

    return 0;
}
