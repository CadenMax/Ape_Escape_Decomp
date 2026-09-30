#include "ctx.h"

typedef struct Unk8005815CSub Unk8005815CSub;

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Unk84D64 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    void (*unk4)(struct Unk84D64 *, s32);
    s32 unk8;
    Unk8005815CSub *unkC;
    Vec8 *unk10;
    Vec8 unk14;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
} Unk84D64;

void Projectile_End_80084C90(Unk84D64 *arg0, s32 arg1) {
    if (arg0->unk4 != 0) {
        arg0->unk4(arg0, arg1);
    }
    arg0->unk0 = 1;
    arg0->unkC = 0;
}
