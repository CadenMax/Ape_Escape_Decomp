#include "ctx.h"

typedef struct Sub88 {
    u8 pad0[0xC];
    u16 unkC;
} Sub88;

typedef struct Entity {
    u8 pad0[0x24];
    s16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    s16 unk2C;
    u8 pad2E[0x46 - 0x2E];
    u16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    Sub88 *unk88;
    u8 pad8C[0xB4 - 0x8C];
    s32 unkB4;
} Entity;

extern s32 func_8005830C(s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);

void func_8014033C(Entity *arg0) {
    if (func_8005830C((s32) arg0, 0) == 6) {
        arg0->unk80 = 4;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        Obj_PlaySE_80055424(arg0, 0x51);
        return;
    }
    arg0->unkB4 = func_80058240(arg0, 0x96, arg0->unk24,
                                (s16) (arg0->unk28 - (((s32) (arg0->unk46 << 0x10)) >> 0x11)),
                                arg0->unk2C, arg0->unk48, arg0->unk4A);
}
