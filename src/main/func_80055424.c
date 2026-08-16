#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[2];
    u16 unk28;
    u8 pad2A[2];
    u16 unk2C;
} Struct80055424;

extern void func_80087AF8(s32, Vec16_3 *);

void func_80055424(Struct80055424 *arg0, s32 arg1) {
    Vec16_3 local;
    Vec16_3 temp;

    temp.x = arg0->unk24;
    temp.y = arg0->unk28;
    temp.z = arg0->unk2C;
    local = temp;
    func_80087AF8(arg1, &local);
}
