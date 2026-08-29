#include "ctx.h"

typedef struct Entity {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    s16 unk5C;
    char pad5E[0x74 - 0x5E];
    s32 unk74;
    char pad78[0x7C - 0x78];
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x96 - 0x8C];
    s16 unk96;
    char pad98[0x9C - 0x98];
    s16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    s8 unkC8;
    char padC9[0xE0 - 0xC9];
    s32 unkE0;
} Entity;

extern s32 func_80057160(Entity *, s32, s32);
extern void func_80055F3C(Entity *, s32);

void func_8013D684(Entity *arg0) {
    arg0->unkA0 = 0x32;
    arg0->unkB0 = 0x5B;
    arg0->unkC8 = 5;
    arg0->unk44 = 0x50;
    arg0->unk46 = 0x82;
    arg0->unkE0 &= ~0x1000;
    arg0->unk96 = 0;
    arg0->unk28 = arg0->unk9C - 0x12C;
    arg0->unkE0 &= ~0x2000;
    arg0->unk74 = func_80057160(arg0, 7, 0x5E);
    arg0->unk7C = -1;
    func_80055F3C(arg0, 6);
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
}
