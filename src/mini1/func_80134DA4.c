#include "ctx.h"

typedef struct UnkStruct8017EBB8 {
    u8 pad0[0xE8];
    s16 unkE8;
    u8 padEA[0x100 - 0xEA];
    u8 unk100;
    u8 pad101[0x1F];
} UnkStruct8017EBB8;

extern UnkStruct8017EBB8 D_8017EBB8[];
extern s32 func_80132B44(s16 arg0);

void func_80134DA4(s16 arg0, s32 arg1) {
    UnkStruct8017EBB8 *p;

    p = D_8017EBB8;
    p += arg0;
    if (func_80132B44(arg0) == 0) {
        p->unkE8 = arg1 & 0x3FFF;
        p->unk100 = 1;
    }
}
