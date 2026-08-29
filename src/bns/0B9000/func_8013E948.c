#include "ctx.h"

typedef struct Entity {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x9C - 0x2C];
    s16 unk9C;
    char padA0[0xAA - 0x9E];
    s16 unkAA;
} Entity;

extern void func_80055A08(Entity *, s32);
extern s32 func_8002FB70(s32);

void func_8013E948(Entity *arg0) {
    s32 temp;
    func_80055A08(arg0, 0x10);
    temp = ((func_8002FB70(arg0->unkAA) << 7) >> 12) + 0xC8;
    arg0->unk28 = arg0->unk9C - temp;
}
