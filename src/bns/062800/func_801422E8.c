#include "ctx.h"

typedef struct AnimEntry {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
} AnimEntry;

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 pad2E[0x5C - 0x2E];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u16 unk5E;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[0x7F - 0x66];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 pad80[0x88 - 0x80];
    /* 0x88 */ AnimEntry *unk88;
    /* 0x8C */ u8 pad8C[0x8F - 0x8C];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ u8 pad90[0x94 - 0x90];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ u8 pad9A[0xBC - 0x9A];
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ u8 padC2[0xE0 - 0xC2];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);

void func_801422E8(Entity *arg0) {
    if (((arg0->unkE0 >> 2) & 1) == 0) {
        if ((arg0->unk7F == 2) &&
            (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 7)) {
            arg0->unk94 = (arg0->unk60 * 15) >> 11;
            arg0->unk96 = (arg0->unk62 * 15) >> 11;
            arg0->unk98 = (arg0->unk64 * 15) >> 11;
            arg0->unkBC = arg0->unk24 + (arg0->unk94 * 2);
            arg0->unkBE = arg0->unk28 + (arg0->unk96 * 2);
            arg0->unkC0 = arg0->unk2C + (arg0->unk98 * 2);
            Obj_PlaySE_80055424(arg0, 0x4D);
            arg0->unk8F = 1;
            arg0->unkE0 |= 1;
        }
    }
}
