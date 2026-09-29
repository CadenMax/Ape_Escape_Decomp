#include "ctx.h"

typedef struct Unk70 {
    unsigned char unk00[0x14];
    s32 unk14;
    unsigned char unk18[0x58];
} Unk70;

typedef struct UnkBig {
    unsigned char unk00[0x4078];
} UnkBig;

typedef struct UnkEC410 {
    unsigned char unk00[0xC];
    s32 unkC;
    unsigned char unk10[0x70];
    UnkBig arr[1];
} UnkEC410;

extern Unk70 D_80141E40[];
extern UnkEC410 D_800EC410;
extern s32 D_800E7DC0;

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Unk70 *, s32);
extern void Model_ProjectVerts_80016A80(Unk70 *);
extern void func_80016EDC(UnkBig *, s32 *, Unk70 *);

void func_8013D208(s32 arg0) {
    Unk70 *sp;

    sp = &D_80141E40[arg0];
    if (func_80051430(&sp->unk14 + 4, 0, 0) == 0) {
        func_8001486C(&sp->unk18[0x48], sp->unk14);
        Model_PoseBones_800157A0(sp, 3);
        Model_ProjectVerts_80016A80(sp);
        func_80016EDC(&D_800EC410.arr[D_800EC410.unkC], &D_800E7DC0, sp);
    }
}
