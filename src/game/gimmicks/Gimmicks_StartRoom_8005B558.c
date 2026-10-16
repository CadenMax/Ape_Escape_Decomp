#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 count;
    s16 unk2;
    s16 first;                          // SpawnGroup.first
    s16 pad6;
} Group;

typedef struct {
    s32 (*fn)(SpawnEntry *);
    s32 update;                         // handler run every frame
    Group *grp;
} Entry;

extern Game D_800EC410_game;
extern Entry *D_800AF948_gimmickTables[];

extern void Gimmicks_RestoreStates_8005AF6C(void);
extern s32 Gimmicks_LoadSaveProgress_8005B338(void);

s32 Gimmicks_StartRoom_8005B558(void) {
    Entry *tbl;
    Group *grp;
    s32 i, j;

    tbl = D_800AF948_gimmickTables[D_800EC410_game.room];
    if (tbl == 0) {
        D_800EC410_game.gimmickGroupCount = 0;
        return 0;
    }
    Gimmicks_RestoreStates_8005AF6C();
    Gimmicks_LoadSaveProgress_8005B338();
    for (i = 0; tbl[i].fn != 0; i++) {
        if (i < D_800EC410_game.gimmickGroupCount) {
            tbl[i].grp = &((Group *)D_800EC410_game.gimmickGroups)[i];
            tbl[i].grp->unk2 = 0;
            grp = tbl[i].grp;
            for (j = 0; j < grp->count; j++)
                tbl[i].fn(&D_800EC410_game.gimmickEntries[grp->first + j]);
        } else {
            tbl[i].fn(0);
        }
    }
    return 0;
}
