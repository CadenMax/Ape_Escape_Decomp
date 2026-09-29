#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    char pad2E[0x46 - 0x2E];
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    char pad4C[0x5C - 0x4C];
    /* 0x5C */ s16 unk5C;
    char pad5E[0x7F - 0x5E];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ s8 unk80;
    char pad81[0x88 - 0x81];
    /* 0x88 */ struct Sub *unk88;
    char pad8C[0xB4 - 0x8C];
    /* 0xB4 */ s32 unkB4;
} Entity;

typedef struct Sub {
    char pad0[0xC];
    /* 0xC */ s16 unkC;
} Sub;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);

void func_8013DA94(Entity *arg0) {
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unk80 = 4;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        Obj_PlaySE_80055424(arg0, 0x51);
        return;
    }
    arg0->unkB4 = func_80058240(arg0, 0x96, arg0->unk24, (s16) (arg0->unk28 - (arg0->unk46 >> 1)), arg0->unk2C, arg0->unk48, arg0->unk4A);
}
