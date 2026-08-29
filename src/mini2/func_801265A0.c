#include "ctx.h"

typedef struct Unk8016F3F0 {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF[0x11];
    /* 0x20 */ s32 unk20;
} Unk8016F3F0;

typedef struct Unk8016E370 {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[0x12];
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u8 pad1C[0xC];
    /* 0x28 */ s16 unk28;
    /* 0x2A */ u8 pad2A[0x3C];
} Unk8016E370;

typedef struct Unk8016F3F8 {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ Unk8016F3F0 *unk10;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 pad21[0xFF];
} Unk8016F3F8;

typedef struct Unk8016ED00 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Unk8016F3F0 *unk4;
    /* 0x08 */ s32 unk8;
} Unk8016ED00;

extern Unk8016E370 D_8016E370[];
extern Unk8016F3F8 D_8016F3F8[];
extern Unk8016ED00 D_8016ED00[];
extern Unk8016F3F0 *D_8016F3F0;
extern u8 *D_8016F3F4;
extern Unk8016F3F0 *D_80170F4C;

extern s16 func_80126704(s32, s32);

void func_801265A0(u8 arg0) {
    Unk8016F3F8 *b;
    Unk8016E370 *base;
    Unk8016E370 *ent;
    s32 off;

    b = D_8016F3F8;
    base = D_8016E370;
    ent = &base[arg0];
    b += ent->unk6;
    if (ent->unk1A != 0) {
        D_8016F3F0 = D_8016ED00[b->unk20].unk4;
        D_80170F4C = (Unk8016F3F0 *)((u8 *)D_8016ED00[b->unk20].unk4 + D_8016F3F0->unk20 + (ent->unk4 * 0x10 + 0x10));
    } else {
        D_80170F4C = (Unk8016F3F0 *)((u8 *)b->unk10 + (ent->unk4 * 0x10 + 0x10));
    }
    D_8016E370[arg0].unk28 = D_80170F4C->unkE;
    off = arg0 * 0x10;
    *(s16 *)(D_8016F3F4 + off) = func_80126704(arg0, 0);
    *(s16 *)(D_8016F3F4 + off + 2) = func_80126704(arg0, 1);
}
