#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x96 - 0x8C];
    s16 unk96;
    char pad98[0x9A - 0x98];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xC8 - 0xA0];
    u8 unkC8;
    char padC9[0xDD - 0xC9];
    u8 unkDD;
    char padDE[0xE0 - 0xDE];
    u32 unkE0;
} Actor;

extern s32 D_800EC2C8;
extern s32 D_80144650;
extern u8 D_800E7861;

extern void func_8013FBDC(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013F718(Actor *);
extern s32 func_8013F8BC(Actor *);
extern void func_8005698C(Actor *);
extern void func_8013DAC8(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013F850(Actor *);
extern void func_8013ECCC(Actor *);
extern void func_8013F800(Actor *);
extern s32 Player_WithinXZ_80057114(s16, s16, s32);
extern void func_80051DEC(Actor *);
extern void func_800570F4(Actor *, s32);
extern s32 func_800564AC(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013E990(Actor *);
extern s32 func_8013F318(Actor *);
extern void func_8013F390(Actor *, s32, s32);
extern s32 func_8013FAD4(Actor *);
extern void func_8013F4C8(Actor *);
extern void func_8013F630(Actor *);
extern void func_8013F1B0(Actor *);
extern void func_8013FB24(Actor *);

void func_8013FD38(Actor *arg0) {
    s32 d;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013FBDC(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013F718(arg0);
    if (func_8013F8BC(arg0) != 0) {
        return;
    }
    func_8005698C(arg0);
    switch (arg0->unk80) {
    case 12:
        if (arg0->unk88[arg0->unk7F].unk0 + 3 < arg0->unk5C) {
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        func_8013DAC8(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013F850(arg0);
        }
        break;
    case 13:
        func_8013ECCC(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013F800(arg0);
        }
        break;
    case 1:
        if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0x800) != 0) {
            if (((arg0->unk9C - D_800EC2C8) < 0 ? -(arg0->unk9C - D_800EC2C8) : (arg0->unk9C - D_800EC2C8)) < 200) {
                D_80144650++;
                arg0->unk80 = 2;
            }
        }
        break;
    case 2:
        if (D_80144650 == D_800E7861) {
            arg0->unk80 = 3;
            arg0->unk7F = 12;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unkC8 = 12;
            arg0->unk96 = 0;
            func_80051DEC(arg0);
        }
        break;
    case 3:
        func_8005698C(arg0);
        arg0->unk96 += 7;
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk0 + 0x28);
        if (func_800564AC(arg0) != 0) {
            arg0->unk80 = 5;
            Obj_PlaySE_80055424(arg0, 0x4B);
            Obj_PlaySE_80055424(arg0, 0x8D);
            func_8013E990(arg0);
        }
        break;
    case 5:
        func_8005698C(arg0);
        if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk2) {
            break;
        }
        arg0->unk80 = 4;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0].unk0;
        break;
    case 4:
        func_8013F318(arg0);
        break;
    case 11:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 && func_8013F318(arg0) == 0) {
            arg0->unk80 = 4;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
        }
        break;
    case 6:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 7;
            arg0->unk7F = 10;
            arg0->unk5C = arg0->unk88[10].unk0;
        }
        break;
    case 7:
        func_8013F390(arg0, 0, 0);
        func_8013F390(arg0, 4, 0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 && func_8013FAD4(arg0) == 0) {
            arg0->unk80 = 8;
            Obj_Countdown_800558AC(arg0, 0x14);
        }
        break;
    case 8:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk0);
        if (func_8013FAD4(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 11;
            arg0->unk7F = 11;
            arg0->unk5C = arg0->unk88[11].unk0;
        }
        break;
    case 9:
        func_8013F4C8(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 - 1) {
            arg0->unkDD = 1;
            arg0->unk80 = 11;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
        }
        break;
    case 10:
        func_8013F630(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (arg0->unk7F == 5) {
                arg0->unk7F = 6;
                arg0->unk5C = arg0->unk88[6].unk0;
            } else {
                arg0->unk80 = 11;
                arg0->unk7F = 7;
                arg0->unk5C = arg0->unk88[7].unk0;
                func_8013F1B0(arg0);
            }
        }
        break;
    }
    func_8013FB24(arg0);
}
