#include "ctx.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

typedef struct Entity {
    u8 pad00[0x24];
    s32 unk24;
    u8 pad28[0x2C - 0x28];
    s32 unk2C;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    u8 pad48[0x5C - 0x48];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x7D - 0x66];
    s8 unk7D;
    u8 pad7E;
    u8 unk7F;
    u8 unk80;
    s8 unk81;
    u8 pad82[0x88 - 0x82];
    AnimFrame *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xAC - 0xA2];
    s16 unkAC;
    u8 padAE[0xB0 - 0xAE];
    s16 unkB0;
    u8 padB2[0xC8 - 0xB2];
    s8 unkC8;
    u8 padC9[2];
    s8 unkCB;
    u8 padCC[0xDC - 0xCC];
    s8 unkDC;
    u8 padDD[3];
    u32 unkE0;
} Entity;

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void func_8013F380(void);
extern void func_80058154(Entity *, s16);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_80056BE4(s32, s32, s32);
extern void func_8013F818(Entity *);

void func_8013F894(Entity *arg0) {
    s32 state;
    s32 angle;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unkC8 = 5;
        arg0->unk44 = 0x50;
        arg0->unk46 = 0xE6;
        arg0->unk81 = 6;
        arg0->unk7D = 9;
        arg0->unkDC = 1;
        arg0->unkE0 &= ~1;
        angle = arg0->unkAC + 0x800;
        arg0->unkE0 &= ~0x1000;
        arg0->unkAC = angle % 0x1000;
        arg0->unk60 = func_8002FC40(arg0->unkAC);
        arg0->unk64 = func_8002FB70(arg0->unkAC);
        func_8013F380();
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0].unk0;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    state = arg0->unk80;
    switch (state) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x600) != 0) {
            arg0->unk80 = 2;
            arg0->unk7F = state;
            arg0->unk5C = arg0->unk88[1].unk0;
        }
        break;
    case 2:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            func_80056BE4(0x18, 0, arg0->unkCB);
            arg0->unkE0 &= ~1;
        }
        break;
    case 3:
        if (arg0->unkE0 & 1) {
            arg0->unk80 = 1;
        }
        break;
    }
    func_8013F818(arg0);
}
