#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ u8 unk00[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 unk18[0x0C];
    /* 0x24 */ u8 unk24[0x3C];
    /* 0x60 */ u8 unk60[0x10];
} Thing;

typedef struct Elem {
    u8 unk00[0x4078];
} Elem;

typedef struct EC {
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10[0x70];
    /* 0x80 */ Elem elems[1];
} EC;

extern Thing D_80141788[];
extern EC D_800EC410;
extern u8 D_800E7DC0[];

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void func_80016EDC(Elem *, u8 *, Thing *);

void func_8013D41C(s32 arg0) {
    Thing *thing;

    thing = &D_80141788[arg0];
    if (func_80051430(thing->unk24, 0, 0) == 0) {
        func_8001486C(thing->unk60, thing->unk14);
        Model_PoseBones_800157A0(thing, 3);
        Model_ProjectVerts_80016A80(thing);
        func_80016EDC(&D_800EC410.elems[D_800EC410.unkC], D_800E7DC0, thing);
    }
}
