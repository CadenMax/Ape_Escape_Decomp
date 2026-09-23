#include "ctx.h"

typedef struct {
    u8 data[0x18];
} Obj;

typedef struct {
    s16 count;
    s16 pad;
    s16 start;
} Group;

typedef struct {
    s32 unk0;
    s32 (*fn)(Obj *);
    Group *grp;
} Entry;

typedef struct {
    char pad0[0x8100];
    u32 unk8100;
    char pad8104[0x2A];
    u16 unk812E;
    char pad8130[0xF8];
    Obj *unk8228;
    char pad822C[0x6C];
    s16 unk8298;
} GameState;

extern GameState D_800EC410;
extern Entry *D_800AF948[];

s32 func_8005B6AC(void) {
    Entry *tbl;
    Group *grp;
    s32 i, j;

    tbl = D_800AF948[D_800EC410.unk812E];
    if (tbl == 0)
        return 0;
    D_800EC410.unk8298 = -1;
    for (i = 0; tbl[i].fn != 0; i++) {
        if (tbl[i].grp == 0) {
            tbl[i].fn(0);
        } else if (!(D_800EC410.unk8100 & 8)) {
            grp = tbl[i].grp;
            for (j = 0; j < grp->count; j++)
                tbl[i].fn(&D_800EC410.unk8228[grp->start + j]);
        }
    }
    return 0;
}
