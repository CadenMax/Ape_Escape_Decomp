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

extern UnkColor D_800B2A10_trailStyles[];

void Projectile_SetTrail_80084C44(UnkStruct80084C44 *p, s32 trail) {
    p->unk1 |= 0x10;
    p->unk23 = D_800B2A10_trailStyles[trail].unk0;
    p->unk24 = D_800B2A10_trailStyles[trail].unk1;
    p->unk25 = D_800B2A10_trailStyles[trail].unk2;
}
