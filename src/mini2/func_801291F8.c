#include "ctx.h"

typedef struct UnkStruct8017EBB8 {
    u8 unk0[0xE8];
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    u8 unkEE[0x12];
    u8 unk100;
    u8 unk101;
    u8 unk102[0x1E];
} UnkStruct8017EBB8;

extern UnkStruct8017EBB8 D_8016F3F8[];
extern s32 func_80127024(s16 arg0);
extern s16 func_80126E28(s32 arg0, s16 arg1);

void func_801291F8(s16 arg0, s16 arg1, s16 arg2) {
    UnkStruct8017EBB8 *p;

    p = D_8016F3F8;
    p += arg0;
    if (func_80127024(arg0) == 0) {
        p->unkEA = func_80126E28(0x1000, arg1);
        p->unkEC = func_80126E28(0x1000, arg2);
        p->unk101 = 1;
    }
}

void func_80129284(s16 arg0, s32 arg1) {
    UnkStruct8017EBB8 *p;

    p = D_8016F3F8;
    p += arg0;
    if (func_80127024(arg0) == 0) {
        p->unkE8 = arg1 & 0x3FFF;
        p->unk100 = 1;
    }
}
