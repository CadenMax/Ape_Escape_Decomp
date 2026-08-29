#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x64];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Entity;

extern void func_80056220(Entity *, s32);
extern void func_8013DCF8(Entity *, s32, s32, s32);

void func_8013DDA8(Entity *arg0, s16 arg1) {
    s32 temp_a2;
    s32 temp_a3;
    s32 x;
    s32 y;

    func_80056220(arg0, arg1);
    temp_a2 = arg0->unk94;
    x = arg0->unk24 + temp_a2;
    temp_a3 = arg0->unk98;
    y = arg0->unk2C + temp_a3;
    arg0->unk24 = x;
    arg0->unk2C = y;
    func_8013DCF8(arg0, arg1, temp_a2, temp_a3);
}
