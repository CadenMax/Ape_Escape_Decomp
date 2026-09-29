#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s16 unk24;
} Obj;

typedef struct Part {
    char pad0[8];
    s16 unk8;
    s16 unkA;
} Part;

typedef struct Thing {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x50 - 0x30];
    u32 unk50;
    char pad54[0x5C - 0x54];
    s16 unk5C;
    char pad5E[0x74 - 0x5E];
    Part *unk74;
    Part *unk78;
    char pad7C[0x7F - 0x7C];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Entry *unk88;
    char pad8C[0x9C - 0x8C];
    s16 unk9C;
    char pad9E[0xCD - 0x9E];
    u8 unkCD;
    u8 unkCE;
    char padCF[0xDD - 0xCF];
    u8 unkDD;
    char padDE[0xE0 - 0xDE];
    u32 unkE0;
} Thing;

extern void Obj_Countdown_800558AC(Thing *, s32);
extern Obj *func_800721D0(s32);
extern s32 func_80072214(s32);
extern void func_80052600(Thing *);
extern void func_80052884(Thing *);
extern void func_8013F1B0();
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013F800(Thing *);
extern void func_8013F1F4(Thing *, s32);
extern void func_8013F170(Thing *, s32);

s32 func_8013F8BC(Thing *arg0) {
    u32 temp;
    Obj *obj;
    s32 kind;

    if (arg0->unk82 != 0) {
        func_8013F1B0();
        if (arg0->unk81 != 0) {
            if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 1000) != 0) {
                Part *a = arg0->unk74;
                Part *b = arg0->unk78;
                b->unk8 = 0x10;
                a->unk8 = 0x10;
                a->unkA = 0xCB;
                b->unkA = 0xC5;
                arg0->unkCE = 5;
            } else {
                arg0->unkCE = 8;
            }
        } else {
            arg0->unkCE = 9;
        }
        if (arg0->unk9C + 0x600 < arg0->unk28) {
            func_8013F800(arg0);
        }
        return 1;
    }
    temp = arg0->unkE0;
    if ((temp >> 20) & 1) {
        arg0->unkE0 = temp & 0xFFEFFFFF;
        if (arg0->unk81 != 0) {
            if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 1000) != 0) {
                arg0->unk80 = 0xA;
                func_8013F1F4(arg0, 5);
                func_8013F170(arg0, 0x65);
                return 0;
            }
            arg0->unk80 = 9;
            func_8013F1F4(arg0, 8);
            arg0->unkDD = 0;
        } else {
            arg0->unk80 = 0xC;
            arg0->unk7F = 9;
            arg0->unk5C = arg0->unk88[9].unk0;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->unkDD = 0;
        }
    } else if (arg0->unkDD != 0) {
        if ((arg0->unk50 >> 28) == 0xB) {
            obj = func_800721D0((u16) arg0->unk50 & 0xFFF);
            kind = func_80072214((u16) arg0->unk50 & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                arg0->unkCE = arg0->unk7F;
                arg0->unk7F = arg0->unkCD;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                func_80052600(arg0);
                func_80052884(arg0);
                return 1;
            }
        }
    }
    return 0;
}
