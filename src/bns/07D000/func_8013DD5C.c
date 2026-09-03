#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x80];
    u8 unk80;
    u8 unk81[0x5F];
    s32 unkE0;
} Entity;

extern void func_80055424(Entity *, s32);
extern void func_800558AC(Entity *, s32);

void func_8013DD5C(Entity *arg0) {
    arg0->unk80 = 2;
    func_80055424(arg0, 0x6F);
    arg0->unkE0 &= ~1;
    func_800558AC(arg0, 0xA);
}
