#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Entity;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u8 D_80144118[];
extern void func_800702E4(Vec3s *, u8 *, s32, s32, s32);

void func_8013E990(Entity *arg0) {
    Vec3s sp18;

    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28 - 0x1E;
    sp18.z = arg0->unk2C;
    func_800702E4(&sp18, D_80144118, 1, 0, 0);
}
