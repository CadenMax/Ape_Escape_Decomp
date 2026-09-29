#include "ctx.h"

typedef struct Entry {
    s32 unk_00[5];
    s32 unk_14;
    s32 unk_18[22];
} Entry;

typedef struct Item {
    char unk_00[0x4078];
} Item;

typedef struct Table {
    s32 unk_00[3];
    s32 unk_0C;
    s32 unk_10[28];
    Item unk_80[1];
} Table;

extern Entry D_8013F340[];
extern Table D_800EC410;
extern char D_800E7DC0[];

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void func_80016EDC(void *, void *, void *);

void func_8013D700(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Entry *e;

    e = &D_8013F340[arg0];
    if (func_80051430((char *)e + 0x24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        func_8001486C((char *)e + 0x60, e->unk_14);
        func_80030E80(e->unk_14, sp10);
        Model_PoseBones_800157A0(e, 3);
        Model_ProjectVerts_80016A80(e);
        func_80016EDC(&D_800EC410.unk_80[D_800EC410.unk_0C], D_800E7DC0, e);
    }
}
