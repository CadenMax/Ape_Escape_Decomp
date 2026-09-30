#include "ctx.h"

typedef struct Unk {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x74 - 0x66];
    void *unk74;
    u8 pad78[4];
    s32 unk7C;
    u8 pad80[4];
    u8 unk84;
    u8 pad85;
    u8 unk86;
    u8 unk87;
    u8 pad88[8];
    u8 unk90;
    u8 pad91;
    u8 unk92;
    u8 unk93;
} Unk;

typedef struct Unk2 {
    u8 unk0;
    u8 pad1[0xF];
    s32 unk10;
    u8 pad14[8];
    u8 unk1C;
    u8 unk1D;
    u8 pad1E;
    u8 unk1F;
} Unk2;

extern Unk D_80142260_bossBody[1];
extern Unk D_801422F8_weakPoint;
extern Unk2 D_80141880_bossCtl;
extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_stageActorOff;

extern s32 Save_ProgressByte_8009648C(s32);
extern void SpecterLand_BindModel_8013D440(s32, Unk *, void *);
extern void SpecterLand_BossSetAnim_8013EF0C(Unk *, s32);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void SpecterLand_BossSetState_8013EF00(s32);
extern void SpecterLand_BossBombsInit_8013F544(void);
extern void SpecterLand_BossSeekersInit_8013E14C(void);
extern void SpecterLand_BossWreckInit_8013EC5C(void);
extern void SpecterLand_BossDebrisClear_8013D8BC(void);
extern void SpecterLand_BossLoopSEReset_8013DF28(void);
// Room 0x46 stage-actor init: skipped (D_800AF920_stageActorOff = 1) once Save_ProgressByte(8) == 5; the fight itself starts from Gimmick_BossGateUpdate after cutscene 7.
void SpecterLand_BossInit_8013DF90(void) {
    s32 i;
    Unk *p;

    if (Save_ProgressByte_8009648C(8) == 5) {
        D_800AF920_stageActorOff = 1;
        return;
    }
    D_800E6A7E_zako0Status = 0;
    for (i = 0, p = D_80142260_bossBody; i < 1; i++, p++) {
        SpecterLand_BindModel_8013D440(i, p, &p->unk74);
        p->unk87 = 5;
        p->unk86 = 5;
        p->unk84 = 1;
        p->unk24 = 0x600;
        p->unk28 = -0xA00;
        p->unk2C = -0x1B40;
        p->unk60 = 0;
        p->unk62 = 0;
        p->unk64 = 0x1000;
        SpecterLand_BossSetAnim_8013EF0C(p, 0);
        p->unk7C = 0;
        p->unk90 = 0;
        p->unk93 = 0;
        p->unk92 = 0;
        Collision_Set_80071EA4(5, &p->unk24, p);
        p->unk48 = 1;
        p->unk4A = -0x3E00;
        p->unk44 = 0x1C2;
        p->unk46 = 0x168;
    }
    D_80141880_bossCtl.unk0 = 1;
    SpecterLand_BossSetState_8013EF00(0);
    D_80141880_bossCtl.unk10 = 0;
    D_80141880_bossCtl.unk1C = 0;
    D_80141880_bossCtl.unk1D = 0;
    D_80141880_bossCtl.unk1F = 0;
    Collision_Set_80071EA4(5, &D_801422F8_weakPoint.unk24, &D_801422F8_weakPoint);
    D_801422F8_weakPoint.unk4A = 0x4000;
    D_801422F8_weakPoint.unk44 = 0x50;
    D_801422F8_weakPoint.unk48 = 0;
    D_801422F8_weakPoint.unk46 = 0x80;
    SpecterLand_BossBombsInit_8013F544();
    SpecterLand_BossSeekersInit_8013E14C();
    SpecterLand_BossWreckInit_8013EC5C();
    SpecterLand_BossDebrisClear_8013D8BC();
    SpecterLand_BossLoopSEReset_8013DF28();
}
