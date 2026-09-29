#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s16 unk24;
} Obj;

typedef struct Thing {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x5C - 0x54];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    char padCF[0xDD - 0xCF];
    u8 unkDD;
    char padDE[0xE0 - 0xDE];
    u32 unkE0;
} Thing;

extern void Obj_Countdown_800558AC(Thing *, s32);
extern void func_8013E804(Thing *);
extern Obj *func_800721D0(s32);
extern s32 func_80072214(s32);
extern void func_80052600(Thing *);
extern void func_80052884(Thing *);

s32 func_8013E848(Thing *arg0) {
    u32 temp;
    Obj *obj;
    s32 kind;

    temp = arg0->unkE0;
    if ((temp >> 20) & 1) {
        arg0->unkE0 = temp & 0xFFEFFFFF;
        if (arg0->unk81 == 0) {
            arg0->unk80 = 0xC;
            arg0->unk7F = 4;
            arg0->unk5C = arg0->unk88[4].unk0;
            Obj_Countdown_800558AC(arg0, 0x1E);
            return 0;
        }
        func_8013E804(arg0);
        return 0;
    }
    if (arg0->unkDD != 0) {
        if ((arg0->unk50 >> 28) == 0xB) {
            obj = func_800721D0((u16) arg0->unk50 & 0xFFF);
            kind = func_80072214((u16) arg0->unk50 & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                arg0->unkCE = arg0->unk7F;
                arg0->unk7F = arg0->unkCD;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                func_80052600(arg0);
                func_80052884(arg0);
                arg0->unkDD = 0;
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
