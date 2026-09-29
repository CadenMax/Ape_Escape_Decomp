#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x60 - 0x5E];
    s16 unk60;
    char pad62[0x64 - 0x62];
    s16 unk64;
    char pad66[0x7D - 0x66];
    u8 unk7D;
    char pad7E;
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0x9A - 0x90];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    char padA2[0xAC - 0xA2];
    s16 unkAC;
    char padAE[0xC8 - 0xAE];
    u8 unkC8;
    u8 unkC9;
    char padCA[0xCD - 0xCA];
    u8 unkCD;
    char padCE[0xD0 - 0xCE];
    s32 unkD0;
    char padD4[0xDC - 0xD4];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

extern void func_80058154(Actor *, s16);
extern void func_8013D520(Actor *);
extern void func_800570F4(Actor *, s32);
extern void func_8013D790(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s16 func_8013D000(void);
extern s16 func_8013D040(void);
extern void func_8013D608(Actor *);
extern void func_80051DEC(Actor *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void func_8013D660(Actor *, s32);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_8001F624(void *, s16, s16, s32);

void func_8013D914(Actor *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unk44 = 0x8C;
        arg0->unkA0 = 0xC8;
        arg0->unk46 = 0x78;
        arg0->unk4A = -0x4000;
        arg0->unkC8 = 0x19;
        arg0->unk7D = 10;
        arg0->unkCD = 7;
        arg0->unkDC = 1;
        arg0->unkE0 &= ~0x800;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013D520(arg0);
    switch (arg0->unk80) {
    case 1:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        func_8013D790(arg0);
        break;
    case 2:
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 7) {
            Obj_PlaySE_80055424(arg0, 0x69);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 3:
        if (func_8013D000() != 0) {
            arg0->unk80 = 4;
            Obj_PlaySE_80055424(arg0, 0x99);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 6;
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_Countdown_800558AC(arg0, 2);
        }
        break;
    case 4:
        if ((arg0->unk5C - arg0->unk88[arg0->unk7F].unk0) % 10 == 0) {
            Obj_PlaySE_80055424(arg0, 0x99);
        }
        if (func_8013D040() != 0) {
            arg0->unk80 = 5;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unkE0 |= 0x800;
        } else if (func_8013D000() == 0) {
            arg0->unk80 = 3;
        }
        break;
    case 6:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 5;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 5:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if ((arg0->unkE0 >> 11) & 1) {
                func_8013D608(arg0);
                arg0->unkE0 &= ~0x800;
            } else {
                func_80051DEC(arg0);
                arg0->unk80 = 8;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                Obj_Countdown_800558AC(arg0, 0x1E);
            }
        }
        break;
    case 8:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 1;
        }
        break;
    case 7:
        arg0->unkAC = (arg0->unkAC + 0xB6) % 0x1000;
        arg0->unk60 = func_8002FC40(arg0->unkAC);
        arg0->unk64 = func_8002FB70(arg0->unkAC);
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
            arg0->unkC8 = arg0->unkC9 * 2;
            if (arg0->unkC9 < 13) {
                arg0->unkA0 -= 10;
            }
            func_8013D660(arg0, arg0->unkC9 >= 6);
        } else {
            arg0->unkC8 = 0;
            arg0->unk80 = 9;
            arg0->unk8F = 0;
        }
        break;
    case 9:
        if (arg0->unkA0 != 0) {
            arg0->unkA0 -= 10;
            func_8001F624(&arg0->unk24, func_80056C78(arg0, 0, 0, 0), arg0->unkA0, arg0->unkD0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (++arg0->unk8F == 5) {
                arg0->unk80 = 10;
                Obj_Countdown_800558AC(arg0, 0x19);
                arg0->unk24 = arg0->unk9A;
                arg0->unk28 = arg0->unk9C;
                arg0->unk2C = arg0->unk9E;
            } else {
                Obj_Countdown_800558AC(arg0, 0x3C);
            }
        }
        break;
    case 10:
        arg0->unkC8 = 0x19 - arg0->unkC9;
        arg0->unkA0 = (0x19 - arg0->unkC9) * 8;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80051DEC(arg0);
            arg0->unk46 = 0;
            arg0->unkC8 = 0x19;
            arg0->unk80 = 1;
        }
        break;
    }
}
