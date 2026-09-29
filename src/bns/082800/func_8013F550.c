#include "ctx.h"

typedef struct Obj70 {
    s32 unk00[5];
    s32 unk14;
    s32 unk18[3];
    s32 unk24[15];
    s32 unk60[4];
} Obj70;

typedef struct BigEnt {
    u8 pad[0x4078];
} BigEnt;

typedef struct Ctl {
    s32 unk00[3];
    s32 unkC;
    s32 pad[28];
    BigEnt ents[1];
} Ctl;

extern Obj70 D_80144690[];
extern Ctl D_800EC410;
extern s32 D_800E7DC0;

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Obj70 *, s32);
extern void Model_ProjectVerts_80016A80(Obj70 *);
extern void func_80016EDC(BigEnt *, s32 *, Obj70 *);

void func_8013F550(s32 arg0) {
    Obj70 *obj;

    obj = &D_80144690[arg0];
    if (func_80051430(obj->unk24, 0, 0) == 0) {
        func_8001486C(obj->unk60, obj->unk14);
        Model_PoseBones_800157A0(obj, 3);
        Model_ProjectVerts_80016A80(obj);
        func_80016EDC(&D_800EC410.ents[D_800EC410.unkC], &D_800E7DC0, obj);
    }
}
