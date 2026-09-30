#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 count;
    s16 unk2;
    s16 start;
    s16 pad6;
} Group;

typedef struct {
    s32 (*fn)(SpawnEntry *);
    s32 unk4;
    Group *grp;
} Entry;

extern Game D_800EC410;
extern Entry *D_800AF948[];

extern void Gimmicks_RestoreStates_8005AF6C(void);
extern s32 Gimmicks_LoadSaveProgress_8005B338(void);

s32 Gimmicks_StartRoom_8005B558(void) {
    Entry *tbl;
    Group *grp;
    s32 i, j;

    tbl = D_800AF948[D_800EC410.room];
    if (tbl == 0) {
        D_800EC410.spawnGroupCount = 0;
        return 0;
    }
    Gimmicks_RestoreStates_8005AF6C();
    Gimmicks_LoadSaveProgress_8005B338();
    for (i = 0; tbl[i].fn != 0; i++) {
        if (i < D_800EC410.spawnGroupCount) {
            tbl[i].grp = &((Group *)D_800EC410.spawnGroups)[i];
            tbl[i].grp->unk2 = 0;
            grp = tbl[i].grp;
            for (j = 0; j < grp->count; j++)
                tbl[i].fn(&D_800EC410.spawnEntries[grp->start + j]);
        } else {
            tbl[i].fn(0);
        }
    }
    return 0;
}
