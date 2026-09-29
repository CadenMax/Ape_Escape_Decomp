#include "ctx.h"

typedef struct Entry {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
} Entry;

typedef struct Obj {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x60 - 0x18];
    u8 unk60[0x80];
    u32 unkE0;
} Obj;

extern Entry D_8013FC50[];

extern void func_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void func_80051640(Obj *, s32, s32, Entry *);

s32 func_8013E134(Obj *arg0) {
    s32 i;

    if (((arg0->unkE0 >> 2) & 1) == 0) {
        func_80014824(&arg0->unk60, arg0->unk14);
        Model_PoseBones_800157A0(arg0, 3);
        for (i = 4; i >= 0; i--) {
            func_80051640(arg0, D_8013FC50[i].unk8, D_8013FC50[i].unkA, &D_8013FC50[i]);
        }
    }
}
