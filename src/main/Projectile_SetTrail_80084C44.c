#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x21];
    u8 unk23;
    u8 unk24;
    u8 unk25;
} UnkStruct80084C44;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} UnkColor;

extern UnkColor D_800B2A10[];

void Projectile_SetTrail_80084C44(UnkStruct80084C44 *arg0, s32 arg1) {
    arg0->unk1 |= 0x10;
    arg0->unk23 = D_800B2A10[arg1].unk0;
    arg0->unk24 = D_800B2A10[arg1].unk1;
    arg0->unk25 = D_800B2A10[arg1].unk2;
}
