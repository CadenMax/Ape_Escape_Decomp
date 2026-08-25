#include "ctx.h"

typedef struct UnkStruct8017EBB8 {
    u8 unk0[0xEA];
    s16 unkEA;
    s16 unkEC;
    u8 unkEE[0x13];
    u8 unk101;
    u8 unk102[0x1E];
} UnkStruct8017EBB8;

extern UnkStruct8017EBB8 D_8017EBB8[];
extern s32 func_80132B44(s16 arg0);
extern s16 func_80132948(s32 arg0, s16 arg1);

void func_80134D18(s16 arg0, s16 arg1, s16 arg2) {
    UnkStruct8017EBB8 *p;

    p = D_8017EBB8;
    p += arg0;
    if (func_80132B44(arg0) == 0) {
        p->unkEA = func_80132948(0x1000, arg1);
        p->unkEC = func_80132948(0x1000, arg2);
        p->unk101 = 1;
    }
}
