#include "ctx.h"

typedef struct UnkSub {
    u8 pad0[0x18];
    u16 unk18;
} UnkSub;

typedef struct Entity {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x7];
    UnkSub *unk88;
    u8 pad8C[0x22];
    s16 unkAE;
} Entity;

extern s32 func_8005656C(Entity *, s32, s32, s32, s32);
extern void func_8013E804(Entity *);
extern void func_8013E2A4(Entity *, s32);

void func_8013E99C(Entity *arg0) {
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0x400) == 0) {
        func_8013E804(arg0);
        return;
    }
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0x800) == 0) {
        arg0->unk80 = 5;
        arg0->unk7F = 6;
        arg0->unk5C = arg0->unk88->unk18;
        func_8013E2A4(arg0, 0);
        arg0->unkAE = 0;
    }
}
