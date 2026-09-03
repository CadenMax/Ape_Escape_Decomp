#include "ctx.h"

typedef struct Sub88 {
    char pad0[0x12];
    u16 unk12;
} Sub88;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    s16 unk5C;
    char pad5E[0x74 - 0x5E];
    s32 unk74;
    s32 unk78;
    s8 unk7C;
    char pad7D[2];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    char pad82[0x88 - 0x82];
    Sub88 *unk88;
    u16 unk8C;
    char pad8E[0xA0 - 0x8E];
    s16 unkA0;
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    char padAA[0xCB - 0xAA];
    s8 unkCB;
    char padCC[0xE0 - 0xCC];
    s32 unkE0;
} Entity;

extern s32 D_80143160;
extern s32 D_80143164;
extern s32 D_80143168;

extern s32 func_80057160(Entity *, s32, s32);
extern void func_80056BE4(s32, s32, s32);
extern void func_8005868C(Entity *, s32);
extern void func_80052058(Entity *, s32);
extern void func_8013DF48(void);
extern void func_800575A8(void *);
extern void func_8013E1E0(void);

void func_8013E8A8(Entity *arg0) {
    arg0->unkA0 = 0x15E;
    arg0->unk44 = 0x12C;
    arg0->unk46 = 0x30C;
    arg0->unk4A = -0x3F00;
    arg0->unk48 = 0;
    arg0->unkE0 &= ~0x1000;
    arg0->unk81 = 0x24;
    arg0->unkE0 &= ~0x8000;
    arg0->unk7C = -1;
    arg0->unkE0 |= 0x2000;
    arg0->unk74 = func_80057160(arg0, 0xA, 0x78);
    arg0->unk78 = func_80057160(arg0, 9, 0x6F);
    func_80056BE4(0x50, 0, arg0->unkCB);
    func_80056BE4(0x50, 0, arg0->unkCB);
    D_80143164 = 0;
    D_80143160 = 0;
    D_80143168 = 0;
    arg0->unkA8 = 0;
    if (arg0->unk8C != 0) {
        func_8005868C(arg0, 1);
    }
    arg0->unk80 = 1;
    arg0->unk7F = 4;
    arg0->unk5C = arg0->unk88->unk12 - 1;
    func_80052058(arg0, 0x78);
    func_8013DF48();
    func_800575A8(func_8013E1E0);
}
