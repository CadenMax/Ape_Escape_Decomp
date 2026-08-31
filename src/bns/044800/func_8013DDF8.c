#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

typedef struct Entity8013DDF8 {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Entity8013DDF8;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void func_8006B37C(Vec3s *arg0);

void func_8013DDF8(Entity8013DDF8 *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    sp10 = sp18;
    func_8006B37C(&sp10);
}
