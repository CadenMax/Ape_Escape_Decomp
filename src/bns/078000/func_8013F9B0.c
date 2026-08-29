#include "ctx.h"

typedef struct Thing {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Thing;

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

extern void *func_800A3820(void *dst, s32 c, s32 n);
extern void func_8006B37C(Vec4s *v);

void func_8013F9B0(Thing *arg0) {
    Vec4s b;
    Vec4s a;

    func_800A3820(&a, 0, 8);
    a.x = arg0->unk24;
    a.y = arg0->unk28;
    a.z = arg0->unk2C;
    b = a;
    func_8006B37C(&b);
}
