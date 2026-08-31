#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x94 - 0x2E];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA6 - 0xA0];
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
} Entity;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80055544(Entity *, s16 *, s32, s32);
extern void func_80056364(Entity *, s32);

void func_8013D514(Entity *arg0) {
    s32 angle;
    s32 tempX;
    s32 tempZ;

    angle = arg0->unkAA + 0x22;
    arg0->unkAA = angle - ((angle / 0x1000) * 0x1000);

    tempX = (func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12;
    arg0->unk94 = (arg0->unk9A + tempX) - arg0->unk24;

    tempZ = (func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12;
    arg0->unk96 = arg0->unk9C - arg0->unk28;
    arg0->unk98 = (arg0->unk9E + tempZ) - arg0->unk2C;

    func_80055544(arg0, &arg0->unk94, 0x3C, 0);
    func_80056364(arg0, 0x40);
}
