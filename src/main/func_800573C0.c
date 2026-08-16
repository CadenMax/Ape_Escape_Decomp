#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;

typedef struct {
    s8 pad[0x24];
    u16 unk24;
    s8 pad2[2];
    u16 unk28;
    s8 pad3[2];
    u16 unk2C;
} Struct800573C0;

extern void func_8006B42C(Vec16 *arg0, s32 arg1);

void func_800573C0(Struct800573C0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec16 local;
    s32 temp_a2;

    local.x = arg0->unk24 + arg1;
    temp_a2 = arg2 + 0x80;
    local.y = arg0->unk28 - temp_a2;
    local.z = arg0->unk2C + arg3;
    func_8006B42C(&local, arg1);
}
