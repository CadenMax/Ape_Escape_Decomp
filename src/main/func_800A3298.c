#include "ctx.h"

typedef struct Unk800F7680 {
    u8 pad0[0x1E];
    u8 unk1E;
    u8 unk1F;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk800F7680;

extern Unk800F7680 D_800F7680;

extern s32 func_800A1478(void);
extern s16 func_800A127C(s32, s16);
extern s32 func_8009EA20(s32 arg0, s32 arg1, s32 arg2);

s16 func_800A3298(u8 arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5) {
    Unk800F7680 *ptr;
    u8 var_s4;

    ptr = &D_800F7680;
    var_s4 = arg0;
    if (func_800A1478() != 0) {
        return -1;
    }
    if (arg0 & 0x80) {
        var_s4 = arg0 & 0x7F;
        ptr->unk1F = 1;
    }
    ptr->unk22 = func_800A127C(0x1000, arg3);
    ptr->unk24 = func_800A127C(0x1000, arg4);
    ptr->unk20 = arg5;
    ptr->unk1E = 1;
    return func_8009EA20(var_s4, arg1, arg2);
}
