#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x9A - 0x30];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Entity;

extern s32 func_80056E9C(s32 x, s32 y, s32 z);

void func_8013EABC(Entity *e) {
    func_80056E9C(e->unk24 - e->unk9A, e->unk2C - e->unk9E, 0x32);
}
