#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char unk66[0x42];
    u16 unkA8;
} Entity;

extern void func_80056DE4(Entity *, s32, s32, s32);

void func_8013DF8C(Entity *arg0) {
    s32 temp;

    func_80056DE4(arg0, 0, 0, -4);
    temp = (s32) ((s32) (arg0->unkA8 << 0x10) >> 0x13);
    arg0->unk24 += (arg0->unk60 * temp) >> 0xC;
    arg0->unk2C += (arg0->unk64 * temp) >> 0xC;
}
