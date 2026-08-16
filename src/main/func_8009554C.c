#include "ctx.h"

extern u16 D_800B38A0;
extern u16 D_800B38A2;

typedef struct {
    char pad0[0x8100];
    s32 unk8100;
    char pad8104[0x812E - 0x8104];
    s16 unk812E;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_80032D58(s32 arg0, s32 arg1, s32 arg2);
extern void func_8004BC7C(void);

s32 func_8009554C(void) {
    D_800B38A0 = 0x50;
    D_800B38A2 = 0;
    D_800EC410.unk8100 = 0;
    func_80032D58(1, D_800EC410.unk812E, 1);
    func_8004BC7C();
    return 0;
}
