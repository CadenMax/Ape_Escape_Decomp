#include "ctx.h"

typedef struct Struct800585F0 {
    u8 pad0[0x8E];
    u8 unk8E;
    u8 unk8F;
} Struct800585F0;

extern s16 func_80058420(Struct800585F0 *, u8, s8, s16);
extern void func_800584E8(Struct800585F0 *, s8);

s32 func_800585F0(Struct800585F0 *arg0, s16 arg1, s8 arg2, s8 arg3) {
    if (func_80058420(arg0, arg0->unk8E, arg3, arg1) != 0) {
        func_800584E8(arg0, arg2);
        return 1;
    }
    return 0;
}
