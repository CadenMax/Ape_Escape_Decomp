#include "ctx.h"

typedef struct UnkStruct800F5B80 {
    u8 pad00[0xEA];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[0x13];
    u8 unk101;
    u8 pad102[0x1E];
} UnkStruct800F5B80;

extern UnkStruct800F5B80 D_800F5B80[];
extern s32 func_800A1478(void);
extern s16 func_800A127C(s32, s16);

void func_800A3650(s16 arg0, s16 arg1, s16 arg2) {
    UnkStruct800F5B80 *p;

    p = D_800F5B80;
    p += arg0;
    if (func_800A1478() == 0) {
        p->unkEA = func_800A127C(0x1000, arg1);
        p->unkEC = func_800A127C(0x1000, arg2);
        p->unk101 = 1;
    }
}
