#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Obj8013DCD4;

extern void func_800702E4(Vec3s *, void *, s32, s32, s32);
extern u8 D_801411D0[];

void func_8013DCD4(Obj8013DCD4 *arg0) {
    Vec3s sp18;

    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28 - 0x1E;
    sp18.z = arg0->unk2C;
    func_800702E4(&sp18, D_801411D0, 1, 0, 0);
}
