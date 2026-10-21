#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 count;
    s16 pad;
    s16 first;                          // MechanismGroup.first
    s16 pad6;
} Group;

typedef struct {
    s32 init;                           // handler run at room start
    s32 update;                         // handler run every frame
    s32 grp;                            // the group, set at room start
} Entry;

extern Game D_800EC410_game;
extern Entry *D_800AF948_mechanismTables[];

extern s32 Save_GetFlag_8009640C(s16);
extern s16 Save_ProgressByte_8009648C(s16);

s32 Mechanisms_LoadSaveProgress_8005B338(void) {
    Entry *e;
    Entry *tbl;
    Group *grp;
    Mechanism *o;
    s32 i, j;

    if (D_800EC410_game.stage != 0x20) {
        tbl = D_800AF948_mechanismTables[D_800EC410_game.room];
        if (tbl == 0)
            return 0;

        for (i = 0; tbl[i].init != 0; i++) {
            grp = &((Group *)D_800EC410_game.mechanismGroups)[i];
            for (j = 0; j < grp->count; j++) {
                o = &D_800EC410_game.mechanisms[grp->first + j];
                switch (o->type) {
                case 0x22:
                    if (Save_GetFlag_8009640C(o->unk12) != 0)
                        o->unk8 = 1;
                    break;
                case 0x32:
                    o->unk8 = Save_ProgressByte_8009648C(o->unkA);
                    break;
                }
            }
        }
    }

    return 0;
}
