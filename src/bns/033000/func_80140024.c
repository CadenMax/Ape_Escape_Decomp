#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x0C];
    /* 0x24 */ u8 unk24[0x3C];
    /* 0x60 */ u8 unk60[0x10];
} Thing; /* size 0x70 */

typedef struct Ctx {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x70];
    /* 0x80 */ u8 items[1][0x4078];
} Ctx;

extern Thing D_80141240[];
extern Ctx D_800EC410;
extern u8 D_800E7DC0[];

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void func_80016EDC(void *, void *, Thing *);

void func_80140024(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Thing *thing;

    thing = &D_80141240[arg0];
    if (func_80051430(thing->unk24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        func_8001486C(thing->unk60, thing->unk14);
        func_80030E80(thing->unk14, sp10);
        Model_PoseBones_800157A0(thing, 3);
        Model_ProjectVerts_80016A80(thing);
        func_80016EDC(D_800EC410.items[D_800EC410.unkC], D_800E7DC0, thing);
    }
}
