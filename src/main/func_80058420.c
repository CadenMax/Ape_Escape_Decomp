#include "ctx.h"

typedef struct Vec16_80058420 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec16_80058420;

typedef struct Struct800585F0 {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0x64];
    Vec16_80058420 *unk90;
} Struct800585F0;

extern s16 func_80055738(Struct800585F0 *, s16, s16, s16, s32);

s16 func_80058420(Struct800585F0 *arg0, u8 arg1, s8 arg2, s16 arg3) {
    Vec16_80058420 *temp_v1;

    temp_v1 = &arg0->unk90[arg1];
    if (arg2 == 1) {
        return func_80055738(arg0, temp_v1->unk0, temp_v1->unk2, temp_v1->unk4, (s32) arg3);
    }
    return func_80055738(arg0, temp_v1->unk0, arg0->unk28, temp_v1->unk4, (s32) arg3);
}
