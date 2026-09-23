#include "ctx.h"

typedef struct UnkStruct800F5B80 {
    u8 pad0[0xE8];
    s16 unkE8;
    u8 padEA[0x100 - 0xEA];
    u8 unk100;
    u8 pad101[0x1F];
} UnkStruct800F5B80;

extern UnkStruct800F5B80 D_800F5B80[];
extern s32 func_800A1478(s16 arg0);

void func_800A36DC(s16 arg0, s32 arg1) {
    UnkStruct800F5B80 *p;

    p = D_800F5B80;
    p += arg0;
    if (func_800A1478(arg0) == 0) {
        p->unkE8 = arg1 & 0x3FFF;
        p->unk100 = 1;
    }
}
