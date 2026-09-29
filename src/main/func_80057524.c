#include "ctx.h"

typedef struct {
    u8 pad[0x24];
    u16 unk24;
    s32 unk28;
    s32 unk2C;
} Struct80057524;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16_80057524;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_80057524(Struct80057524 *arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Vec16_80057524 local;

    local.x = arg0->unk24 + arg2;
    local.y = arg0->unk28 - arg3;
    local.z = arg0->unk2C + arg4;
    Effect_Spawn_80069918(arg1, &local);
}
