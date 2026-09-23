#include "ctx.h"

typedef struct {
    u8 data[0x18];
} Obj;

typedef struct {
    s16 count;
    s16 unk2;
    s16 start;
    s16 pad6;
} Group;

typedef struct {
    s32 (*fn)(Obj *);
    s32 unk4;
    Group *grp;
} Entry;

typedef struct {
    char pad0[0x812E];
    u16 unk812E;
    char pad8130[0xF4];
    Group *unk8224;
    Obj *unk8228;
    char pad822C[0x64];
    s32 unk8290;
} GameState;

extern GameState D_800EC410;
extern Entry *D_800AF948[];

extern void func_8005AF6C(void);
extern s32 func_8005B338(void);

s32 func_8005B558(void) {
    Entry *tbl;
    Group *grp;
    s32 i, j;

    tbl = D_800AF948[D_800EC410.unk812E];
    if (tbl == 0) {
        D_800EC410.unk8290 = 0;
        return 0;
    }
    func_8005AF6C();
    func_8005B338();
    for (i = 0; tbl[i].fn != 0; i++) {
        if (i < D_800EC410.unk8290) {
            tbl[i].grp = &D_800EC410.unk8224[i];
            tbl[i].grp->unk2 = 0;
            grp = tbl[i].grp;
            for (j = 0; j < grp->count; j++)
                tbl[i].fn(&D_800EC410.unk8228[grp->start + j]);
        } else {
            tbl[i].fn(0);
        }
    }
    return 0;
}
