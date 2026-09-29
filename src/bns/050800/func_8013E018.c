#include "ctx.h"

typedef struct Obj {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x58];
} Obj;

typedef struct Big {
    u8 unk00[0x4078];
} Big;

typedef struct Ctrl {
    u8 unk00[0xC];
    s32 unkC;
    u8 unk10[0x70];
    Big arr[1];
} Ctrl;

extern Obj D_80142270[];
extern Ctrl D_800EC410;
extern u8 D_800E7DC0[];

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void func_80016EDC(void *, void *, Obj *);

void func_8013E018(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Obj *obj = &D_80142270[arg0];
    if (func_80051430((u8 *)obj + 0x24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        func_8001486C((u8 *)obj + 0x60, obj->unk14);
        func_80030E80(obj->unk14, sp10);
        Model_PoseBones_800157A0(obj, 3);
        Model_ProjectVerts_80016A80(obj);
        func_80016EDC(&D_800EC410.arr[D_800EC410.unkC], D_800E7DC0, obj);
    }
}
