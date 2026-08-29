#include "ctx.h"

typedef struct Foo {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Foo;

extern void func_800A3820(void *, int, int);
extern void func_8006B37C(SVECTOR *);

void func_8013EB20(Foo *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->unk24;
    sp18.vy = arg0->unk28;
    sp18.vz = arg0->unk2C;
    sp10 = sp18;
    func_8006B37C(&sp10);
}
