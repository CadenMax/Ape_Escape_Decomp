#include "ctx.h"

typedef struct UnkBlob8 {
    u8 data[8];
} UnkBlob8;

typedef struct Unk8013EA8C {
    /* 0x00 */ u8 unk00[0x44];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u8 unk4C[0x10];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 unk5E[0x2];
    /* 0x60 */ UnkBlob8 unk60;
    /* 0x68 */ u8 unk68[0x17];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ s8 unk80;
    /* 0x81 */ s8 unk81;
    /* 0x82 */ s8 unk82;
    /* 0x83 */ s8 unk83;
    /* 0x84 */ u8 unk84[0x4];
    /* 0x88 */ u16 *unk88;
    /* 0x8C */ u8 unk8C[0x3];
    /* 0x8F */ s8 unk8F;
    /* 0x90 */ u8 unk90[0x10];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 unkA2[0x26];
    /* 0xC8 */ s8 unkC8;
    /* 0xC9 */ s8 unkC9;
    /* 0xCA */ s8 unkCA;
    /* 0xCB */ u8 unkCB[0x10];
    /* 0xDB */ s8 unkDB;
    /* 0xDC */ u8 unkDC[0x4];
    /* 0xE0 */ u32 unkE0_0 : 12;
    /* 0xE0 */ u32 unkE0_12 : 1;
    /* 0xE0 */ u32 unkE0_13 : 8;
    /* 0xE0 */ u32 unkE0_21 : 1;
    /* 0xE0 */ u32 unkE0_22 : 10;
} Unk8013EA8C;

extern Unk8013EA8C D_800E6A20_zako[];

extern void func_8013E934(Unk8013EA8C *, Unk8013EA8C *);
extern void Obj_Countdown_800558AC(Unk8013EA8C *, s32);

void func_8013EA8C(Unk8013EA8C *arg0) {
    Unk8013EA8C *ptr;

    arg0->unkA0 = 0x64;
    arg0->unk48 = 0x800;
    arg0->unk4A = 0xC101;
    arg0->unkDB = 4;
    arg0->unk83 = 2;
    arg0->unk44 = 0x50;
    arg0->unk46 = 0xC8;
    arg0->unk81 = 0xA;
    arg0->unk8F = 0;
    arg0->unkE0_12 = 0;
    ptr = &D_800E6A20_zako[arg0->unkCA];
    arg0->unkE0_21 = 1;
    func_8013E934(arg0, ptr);
    arg0->unk60 = ptr->unk60;
    arg0->unkC8 = 0;
    Obj_Countdown_800558AC(arg0, 0x23);
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
}
