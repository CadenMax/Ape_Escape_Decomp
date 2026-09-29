#include "ctx.h"

typedef struct Entry80140938 {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x58];
} Entry80140938;

typedef struct Big80EC410 {
    u8 unk00[0xC];
    s32 unkC;
    u8 unk10[0x70];
    u8 entries[1][0x4078];
} Big80EC410;

extern Entry80140938 D_80144190[];
extern u8 D_800E7DC0[];
extern Big80EC410 D_800EC410;

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void func_80016EDC(void *, void *, void *);

void func_80140938(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Entry80140938 *ptr;

    ptr = &D_80144190[arg0];
    if (func_80051430((u8 *)ptr + 0x24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        func_8001486C((u8 *)ptr + 0x60, ptr->unk14);
        func_80030E80(ptr->unk14, sp10);
        Model_PoseBones_800157A0(ptr, 3);
        Model_ProjectVerts_80016A80(ptr);
        func_80016EDC(D_800EC410.entries[D_800EC410.unkC], D_800E7DC0, ptr);
    }
}
