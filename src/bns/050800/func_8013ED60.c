#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    char pad48[0x14];
    u16 unk5C;
    char pad5E[0x1E];
    s8 unk7C;
    char pad7D[2];
    u8 unk7F;
    u8 unk80;
    char pad81[7];
    AnimEntry *unk88;
    char pad8C[0x14];
    s16 unkA0;
    char padA2[0x20];
    s16 unkC2;
    char padC4[0xB];
    u8 unkCF;
    char padD0[0x10];
    u32 unkE0;
} Entity;

extern void func_80051E54(Entity *);
extern void func_80051DEC(Entity *);
extern void func_80052058(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80058154(Entity *, s32);
extern void func_8013EC60(Entity *);
extern void func_8013ECA0(Entity *);
extern void func_8013ECE4(Entity *);

void func_8013ED60(Entity *arg0) {
    s32 state;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unk44 = 0xFA;
        arg0->unk46 = 0x200;
        arg0->unk7C = -1;
        arg0->unk80 = 1;
        arg0->unkA0 = 0;
        arg0->unk7F = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unk5C = arg0->unk88->unk0;
        func_80051E54(arg0);
        func_80052058(arg0, 0x84);
        arg0->unkC2 = 0;
        arg0->unkE0 |= 8;
    }
    if (arg0->unkCF == 1) {
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88[1].unk0;
        func_80051DEC(arg0);
        func_80052058(arg0, 0x84);
        Obj_PlaySE_80055424(arg0, 0x5C);
    }
    arg0->unkCF = 0;
    func_80058154(arg0, arg0->unk44);
    state = arg0->unk80;
    switch (state) {
    case 1:
        break;
    case 2:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = state;
            arg0->unk5C = arg0->unk88[2].unk0;
            arg0->unkC2 = 0x12C;
            func_8013EC60(arg0);
            func_8013ECE4(arg0);
        }
        break;
    case 3:
        if (arg0->unkC2 != 0) {
            arg0->unkC2--;
        } else {
            arg0->unk80 = 4;
            arg0->unk7F = state;
            arg0->unk5C = arg0->unk88[3].unk0;
            func_8013ECA0(arg0);
            Obj_PlaySE_80055424(arg0, 0x5E);
        }
        break;
    case 4:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88->unk0;
            func_80052058(arg0, 0x19);
            func_80051E54(arg0);
        }
        break;
    }
}
