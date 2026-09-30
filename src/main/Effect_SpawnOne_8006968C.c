#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Unk8006968CSub;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s32 unk4;
    u8 unk8[0xA];
    s8 unk12;
    s8 unk13;
    Unk8006968CSub unk14;
    u8 unk1C[6];
    s16 unk22;
    u8 unk24[6];
    s16 unk2A;
    u8 unk2C[4];
    s32 unk30;
} Unk8006968C;

extern Unk8006968C *Effect_Alloc_800695A8(void);

// Starts one particle script `arg0` at the given position in a free effect slot.
void Effect_SpawnOne_8006968C(s32 arg0, Unk8006968CSub *arg1, s32 *arg2) {
    Unk8006968C *p;

    p = Effect_Alloc_800695A8();
    p->unk0 = arg0;
    p->unk14 = *arg1;
    if (arg0 < 200) {
        p->unk4 = arg2[arg0];
    } else {
        p->unk4 = arg2[arg0 - 200];
    }
    p->unk3 = -1;
    p->unk30 = 0x2C000000;
    p->unk1 = 0;
    p->unk22 = 0;
    p->unk12 = 0;
    p->unk13 = 0;
    p->unk14.unk6 = 0;
    p->unk2 = 0;
    p->unk2A = 0x7C;
}
