#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xCA - 0xC9];
    s8 unkCA;
    char padCB[0xCF - 0xCB];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
    char padE4[0xE4 - 0xE4];
} Obj;

extern Obj D_800E6A20_zako[];

void func_8013D1BC(Obj *obj) {
    Obj *o = &D_800E6A20_zako[obj->unkCA];

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkB0 = 0x44;
        obj->unkE0 |= 0x42000;
        obj->unkA0 = 0;
        obj->unkC8 = 0;
        obj->unk7F = 3;
        obj->unkE0 &= ~1;
        obj->unk5C = obj->unk88[3].unk0;
        obj->unkE0 |= 8;
    }
    if (obj->unkCF == 1) {
        if (obj->unkE0 & 1) {
            obj->unkC8 = 0;
        } else {
            obj->unkC8 = 10;
        }
        obj->unkCF = 0;
        obj->unkE0 = (obj->unkE0 & ~1) | ((obj->unkE0 & 1) ^ 1);
    }
    if (o->unk80 == 2) {
        obj->unkC8 = 0;
    }
}
