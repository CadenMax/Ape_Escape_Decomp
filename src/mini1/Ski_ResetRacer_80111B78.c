#include "ctx.h"

typedef struct Sub {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Sub;

typedef struct Obj {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x4];
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[0x6];
    s32 unk3C;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[0x2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    u8 pad72[0x2];
    s16 unk74;
    u8 pad76[0x2];
    Sub *unk78[2];
} Obj;

extern s16 D_800BCE86_sessionSeed;
extern s32 Ski_ScrambleSeed_8011F004(s16);

void Ski_ResetRacer_80111B78(Obj *o, s16 arg1) {
    s16 i;
    s32 t;

    o->unkC = 0;
    o->unk14 = 0;
    o->unk10 = 0;
    o->unk1C = 0;
    o->unk3C = 0;
    o->unk34 = 1;
    o->unk20 = 0;
    o->unk66 = 0;
    o->unk22 = 0;
    o->unk68 = 0;
    o->unk24 = 0;
    o->unk62 = 0;
    o->unk26 = 0;
    o->unk64 = 0;
    o->unk2C = 0;
    o->unk6A = 0;
    o->unk6C = 0;
    t = arg1 << 8;
    o->unk6E = (Ski_ScrambleSeed_8011F004(D_800BCE86_sessionSeed + t) & 0x1F) + 4;
    o->unk2E = 0;
    o->unk32 = 0;
    o->unk30 = 0;
    o->unk2A = 0;
    o->unk28 = 0;
    o->unk42 = 0;
    o->unk40 = 0;
    o->unk44 = 0;
    o->unk46 = 0;
    o->unk48 = 0;
    o->unk4A = 0;
    o->unk4C = 0;
    o->unk4E = -1;
    o->unk50 = 0;
    o->unk54 = 0;
    o->unk52 = 0;
    o->unk58 = 0;
    o->unk56 = 0;
    o->unk5A = 0;
    o->unk5C = 0;
    o->unk60 = 0;
    o->unk70 = 0;
    o->unk74 = 0;
    for (i = 0; i < 2; i++) {
        o->unk78[i]->unk8 = 0;
        o->unk78[i]->unk0 = o->unk78[i]->unk4 = -1;
        o->unk78[i]->unkA = 0;
        o->unk78[i]->unkC = 0;
    }
}
