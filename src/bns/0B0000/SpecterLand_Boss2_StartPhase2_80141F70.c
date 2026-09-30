#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24, unk28, unk2C;
    u8 pad30[0x14];
    s16 unk44, unk46, unk48, unk4A;
    u8 pad4C[0x14];
    s16 unk60, unk62, unk64;
    u8 pad66[0xE];
    SVECTOR unk74, unk7C;
    void *unk84;
    s32 unk88;
    u8 unk8C, unk8D, unk8E, unk8F;
} Actor;

typedef struct {
    u8 pad0[8];
    void *unk8;
    u8 unkC, unkD, unkE, unkF;
    s16 unk10, unk12;
    u8 unk14;
    u8 pad15[7];
    u8 unk1C;
    u8 pad1D[2];
    u8 unk1F, unk20;
} State;

extern Actor D_80144A10_coreBox, D_80144978_core;
extern State D_80144BE8_bossCtl;
extern void Collision_Set_80071EA4(s32, void *, Actor *);
extern void SpecterLand_Boss2_BindPartModel_8013D000(s32, Actor *, void *);
extern void SpecterLand_Boss2_SetAnim_801406F8(s32);
extern void SpecterLand_Boss2_RestoreFloor_801423E8(void);
extern void SpecterLand_Boss2_InitFloorPieces_801428A4(void);

void SpecterLand_Boss2_StartPhase2_80141F70(void) {
    Actor *a;
    State *s;

    a = &D_80144A10_coreBox;
    a->unk88 = 0;
    a->unk24 = 0;
    a->unk28 = -0x3200;
    a->unk2C = 0xF28;
    a->unk60 = 0;
    a->unk62 = 0;
    a->unk64 = -0x1000;
    Collision_Set_80071EA4(5, &a->unk24, a);
    a->unk4A = -0x4000;
    a->unk44 = 0x100;
    a->unk46 = 0x100;
    a->unk48 = 0;
    a = &D_80144978_core;
    SpecterLand_Boss2_BindPartModel_8013D000(7, a, &a->unk84);
    a->unk8F = 3;
    a->unk8E = 3;
    a->unk8C = 1;
    a->unk8D = 0;
    a->unk88 = 0;
    a->unk24 = 0;
    a->unk28 = -0x3000;
    a->unk2C = 0x10B8;
    a->unk44 = 0x200;
    a->unk60 = 0;
    a->unk62 = 0;
    a->unk64 = -0x1000;
    a->unk74.vx = 0;
    a->unk74.vy = -0x3200;
    a->unk74.vz = 0xEB8;
    a->unk7C.vx = 0;
    a->unk7C.vy = -0x3100;
    a->unk7C.vz = 0xEB8;
    s = &D_80144BE8_bossCtl;
    s->unkF = 1;
    s->unk8 = a->unk84;
    s->unkC = 0;
    SpecterLand_Boss2_SetAnim_801406F8(0);
    s->unk14 = 0;
    s->unkD = 0;
    s->unk10 = 0x5A;
    s->unk1C = 0;
    s->unk12 = 0;
    s->unk1F = 0;
    s->unk20 = 0;
    SpecterLand_Boss2_RestoreFloor_801423E8();
    SpecterLand_Boss2_InitFloorPieces_801428A4();
}
