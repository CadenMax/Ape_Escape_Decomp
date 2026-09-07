#include "ctx.h"

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    char pad48[2];
    s16 unk4A;
    char pad4C[0x10];
    s16 unk5C;
    char pad5E[0x16];
    s32 unk74;
    s32 unk78;
    s8 unk7C;
    s8 unk7D;
    char pad7E[1];
    s8 unk7F;
    char pad80[1];
    s8 unk81;
    char pad82[6];
    u16 *unk88;
    u16 unk8C;
    char pad8E[0x12];
    s16 unkA0;
    char padA2[0xE];
    s16 unkB0;
    char padB2[0x16];
    s8 unkC8;
    char padC9[0x15];
    s8 unkDE;
    char padDF[1];
    u32 unkE0;
} Entity;

extern s32 func_80057160(Entity *, s32, s32);
extern void func_80051E54(Entity *);
extern void func_80058658(Entity *, s32);
extern void func_8005868C(Entity *, s32);
extern void func_8013D13C(void);
extern s32 D_80145D20;
extern s32 D_80145D24;
extern s32 D_80145D28;
extern s32 D_80145D38;

void func_80140A18(Entity *arg0) {
    arg0->unkA0 = 0xFA;
    arg0->unkB0 = 0x5B;
    arg0->unk81 = 0x14;
    arg0->unk44 = 0xC8;
    arg0->unk46 = 0x2BC;
    arg0->unk7D = 8;
    arg0->unkC8 = 0;
    arg0->unkE0 = (arg0->unkE0 & 0xFCFFFFFF) | 0x01000000;
    arg0->unk4A = -0x4000;
    arg0->unkE0 = (arg0->unkE0 & 0xFFFFEFFF) | 0x00200000;
    arg0->unk7C = -1;
    arg0->unkE0 = arg0->unkE0 | 0x2000;
    arg0->unk74 = func_80057160(arg0, 0x12, 0x135);
    arg0->unk78 = func_80057160(arg0, 0x12, 0x12E);
    D_80145D20 = 0;
    D_80145D24 = 0;
    D_80145D38 = 0;
    D_80145D28 = 1;
    func_80051E54(arg0);
    if (arg0->unk8C != 0) {
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
    }
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    func_8013D13C();
    arg0->unkDE = 0;
}
