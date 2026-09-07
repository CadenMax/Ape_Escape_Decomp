#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Flags {
    u32 b0 : 3;
    u32 b3 : 1;
    u32 b4 : 8;
    u32 b12 : 1;
    u32 b13 : 11;
    u32 b24 : 2;
    u32 b26 : 6;
} Flags;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x4];
    s16 unk4A;
    char pad4C[0x10];
    u16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    char pad81[0x7];
    Anim *unk88;
    u16 unk8C;
    char pad8E[0x12];
    s16 unkA0;
    char padA2[0x27];
    u8 unkC9;
    char padCA[0x5];
    u8 unkCF;
    char padD0[0x10];
    Flags unkE0;
} Entity;

extern void func_8005868C(Entity *, s32);
extern void func_80058154(Entity *, s32);
extern void func_80056E70(Entity *, s32, s32);

void func_8013EF7C(Entity *arg0) {
    int temp_a0;

    if (arg0->unkE0.b3 == 0) {
        arg0->unk44 = 0x118;
        arg0->unk4A = -0x4000;
        arg0->unkE0.b12 = 0;
        arg0->unkE0.b24 = 1;
        arg0->unkA0 = 0;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0].unk0;
        if (arg0->unk8C != 0) {
            func_8005868C(arg0, 1);
        }
        arg0->unkE0.b3 = 1;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unkCF == 1) {
        func_80056E70(arg0, 2, 1);
        arg0->unkC9 = 0x32;
    }
    if (arg0->unkC9 != 0) {
        arg0->unkC9--;
        if (arg0->unkC9 == 0) {
            func_80056E70(arg0, 2, 3);
        }
    }
    temp_a0 = arg0->unk80;
    arg0->unkCF = 0;
    if ((temp_a0 == 2) && (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2)) {
        arg0->unk80 = 1;
        if (arg0->unk7F == 3) {
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
        } else {
            arg0->unk7F = temp_a0;
            arg0->unk5C = arg0->unk88[2].unk0;
        }
    }
}
