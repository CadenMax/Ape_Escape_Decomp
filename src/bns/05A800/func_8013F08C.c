#include "ctx.h"

typedef struct SubEntry {
    s16 unk0;
    u16 unk2;
} SubEntry;

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u8 pad22[0x44 - 0x22];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ u8 pad46[0x5C - 0x46];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 pad5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ u8 pad83[0x88 - 0x83];
    /* 0x88 */ SubEntry *unk88;
    /* 0x8C */ u8 pad8C[0x8F - 0x8C];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ u8 pad90[0x96 - 0x90];
    /* 0x96 */ s16 unk96;
    /* 0x98 */ u8 pad98[0xE0 - 0x98];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern void func_8013EE80();
extern void func_80058154(Entity *, s16);
extern void func_8013ED30(Entity *, s16, s16, s16);
extern void func_8013EEF0(Entity *);
extern void func_8013EFE4(Entity *);
extern s32 func_8013ED9C(Entity *, s32, s32);
extern void func_80051EB8(Entity *, s32);
extern void func_8005218C(Entity *);

void func_8013F08C(Entity *arg0) {
    u16 temp;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013EE80();
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (((arg0->unkE0 >> 2) & 1) == 0) {
        func_8013ED30(arg0, arg0->unk1C, arg0->unk1E, arg0->unk20);
    }
    if (arg0->unk82 != 0) {
        if (arg0->unk96 > 0) {
            func_8013EEF0(arg0);
        }
        return;
    }
    switch (arg0->unk80) {
    case 1:
        func_8013EFE4(arg0);
        return;
    case 2:
        temp = arg0->unk88[arg0->unk7F].unk2;
        if (arg0->unk5C == temp) {
            arg0->unk8F = arg0->unk8F + 1;
            arg0->unk5C = temp - 1;
            if (func_8013ED9C(arg0, 8, arg0->unk8F) != 0) {
                func_80051EB8(arg0, 1);
                func_8005218C(arg0);
            }
        }
        return;
    }
}
