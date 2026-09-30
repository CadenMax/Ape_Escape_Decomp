#include "ctx.h"

typedef struct Unk8013FC48 {
    /* 0x00 */ s8 unk00[0xD];
    /* 0x0D */ s8 unk0D;
    /* 0x0E */ s8 unk0E;
    /* 0x0F */ s8 unk0F[0x21];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s32 unk34;
} Unk8013FC48;

typedef struct Unk8013FDB0 {
    /* 0x00 */ s32 unk00[9];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30[9];
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58[2];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ s16 unk66;
    /* 0x68 */ s16 unk68;
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ s16 unk6E;
    /* 0x70 */ s32 unk70;
} Unk8013FDB0;

extern Unk8013FC48 D_8013FC48[];
extern Unk8013FDB0 D_8013FDB0[];

void GalaxyMonkey_RespawnShip_8013AEA4(s32 arg0) {
    s32 var_v0;
    Unk8013FC48 *temp_a0;
    Unk8013FDB0 *temp_v1;

    temp_v1 = &D_8013FDB0[arg0];
    temp_a0 = &D_8013FC48[arg0];
    if (temp_a0->unk30 <= 0) {
        temp_a0->unk0D = 0;
        return;
    }
    temp_a0->unk30 -= 1;
    temp_v1->unk54 = 0;
    if (arg0 == 0) {
        temp_v1->unk24 = 0x1F4;
        var_v0 = 0x12C;
    } else {
        temp_v1->unk24 = -0x1F4;
        var_v0 = -0x3C;
    }
    temp_v1->unk28 = var_v0;
    temp_v1->unk2C = 0x3D8;
    temp_v1->unk6A = 0x1000;
    temp_v1->unk64 = -0x1000;
    temp_v1->unk68 = 0;
    temp_v1->unk6C = 0;
    temp_v1->unk60 = 0;
    temp_v1->unk62 = 0;
    temp_a0->unk0D = 2;
    temp_a0->unk0E = 0;
}
