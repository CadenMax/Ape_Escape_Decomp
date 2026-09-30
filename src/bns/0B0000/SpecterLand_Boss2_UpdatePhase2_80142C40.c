#include "ctx.h"
#include "player.h"

typedef struct Obj {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x20];
    /* 0x50 */ u32 unk50;
    /* 0x54 */ u8 pad54[8];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 pad5E[2];
    /* 0x60 */ SVECTOR unk60;
    /* 0x68 */ u8 pad68[0x14];
    /* 0x7C */ SVECTOR unk7C;
    /* 0x84 */ u8 pad84[0xA];
    /* 0x8E */ u8 unk8E;
} Obj;

typedef struct AnimCtl {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ void *unk8;
    /* 0x0C */ u32 unkC : 8;
    u32 unkD : 8;
    u32 padE : 16;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u8 pad14[8];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 pad1D[3];
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u16 unk22;
} AnimCtl;

typedef struct Area {
    u8 pad[8];
    u8 unk8;
    u8 pad9[3];
} Area;

typedef struct Hit {
    u8 pad[0x24];
    s16 unk24;
} Hit;

extern Obj D_80144978_core;
extern Obj D_80144A10_coreBox;
extern AnimCtl D_80144BE8_bossCtl;
extern Area D_80145430_floorSections[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7C[];
extern u8 D_80143F18_attackCueRing[];
extern u8 D_80143F00_fxScripts[];
extern u8 D_80144308[];
extern u8 D_801442B4_deathRings[];
extern u8 D_80144014_blastRing[];

extern void Camera_EndSlingshotAim_8004B530(void);
extern void SpecterLand_Boss2_SetAnim_801406F8(s32);
extern void SpecterLand_Boss2_SetPaletteFlash_80140630(s32);
extern void SpecterLand_Boss2_FixedPointBurst_8014081C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8006E614(SVECTOR *, s32, s32, s32);
extern void SpecterLand_Boss2_SpawnChargeSparks_8013E098(SVECTOR *);
extern s32 SpecterLand_Boss2_FloorSectionAt_801424A0(s16, s16);
extern void SpecterLand_Boss2_FireBeam_8013E81C(Obj *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void SpecterLand_Boss2_DronesAttack_8013F964(void);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void SpecterLand_Boss2_ExplodeDrones_8013F9FC(void);
extern void *func_800A3820(void *, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void SpecterLand_Boss2_DrawScreenFlash_80142310(s32);
extern void SpecterLand_Boss2_SpawnShardBurst_8013D4A4(SVECTOR *);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Boss2_RumbleMid_8013DA2C(void);
extern void SpecterLand_Boss2_RumbleWeak_8013DA04(void);
extern void SpecterLand_Boss2_DrawCore_801420BC(Obj *);
extern void SpecterLand_Boss2_AdvanceAnim_80140738(void);
extern Hit *Collision_GetShape_800721D0(s32);
extern void SpecterLand_Boss2_RumbleStrong_8013D9DC(void);
extern void SpecterLand_Boss2_RestoreFloor_801423E8(void);
extern void Player_SetMode_8007B3D4(s32);
extern void SpecterLand_Boss2_UpdateDrones_8013FAA4(void);
extern void SpecterLand_Boss2_UpdateBeams_8013E8D4(void);
extern void SpecterLand_Boss2_UpdateMortars_8013F198(void);
extern void SpecterLand_Boss2_UpdateShards_8013D60C(void);
extern void SpecterLand_Boss2_UpdateChargeSparks_8013E22C(void);
extern void SpecterLand_Boss2_DrawZaps_8013E564(void);
extern void SpecterLand_Boss2_UpdateFloorSections_801425EC(void);
extern void SpecterLand_Boss2_UpdateFloorPieces_80142A48(void);
extern void SpecterLand_Boss2_UpdatePaletteCycle_8014063C(void);
extern void SpecterLand_Boss2_KnockbackPlayer_8013F598(Obj *);

#define RGB(x) ((u8)(x) << 16 | (u8)(x) << 8 | (u8)(x))
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// // Phase 2: the core aims beams at the floor section Spike stands on and breaks it; it opens in state 5, and 3 Spike hits on the D_80144A10_coreBox box end the fight (D_800E6A7E_zako0Status = 1). Room 0x56's gimmick then plays in-stage cutscene 11 and calls Game_Transition(0x12) (stage clear).
void SpecterLand_Boss2_UpdatePhase2_80142C40(void) {
    Obj *o;
    Obj *p;
    Hit *h;
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    SVECTOR v30;
    SVECTOR v38;
    s32 r;
    s32 i;
    u8 c;

    o = &D_80144978_core;
    if (o->unk8E == 0) {
        Camera_EndSlingshotAim_8004B530();
    }
    switch (D_80144BE8_bossCtl.unkC) {
    case 0:
        SpecterLand_Boss2_SetAnim_801406F8(0);
        if (D_80144BE8_bossCtl.unk10 == 0 || --D_80144BE8_bossCtl.unk10 == 0) {
            D_80144BE8_bossCtl.unkC = 1;
            SpecterLand_Boss2_SetAnim_801406F8(1);
            D_80144BE8_bossCtl.unk10 = 0x40;
            D_80144BE8_bossCtl.unk21 = (o->unk8E < 2) ? 2 : 1;
            SpecterLand_Boss2_SetPaletteFlash_80140630(0x32);
            SpecterLand_Boss2_FixedPointBurst_8014081C();
            Sound_PlaySE_800878D0(0x92);
        }
        break;
    case 1:
        if (D_80144BE8_bossCtl.unk10 != 0) {
            func_8006E614(&o->unk7C, D_80144BE8_bossCtl.unk10 * 24, 3, RGB(0x40 - D_80144BE8_bossCtl.unk10));
            if ((D_80144BE8_bossCtl.unk10 & 7) == 0) {
                SpecterLand_Boss2_SpawnChargeSparks_8013E098(&o->unk7C);
            }
            D_80144BE8_bossCtl.unk10--;
        }
        if (D_80144BE8_bossCtl.unk6 == 0) {
            r = SpecterLand_Boss2_FloorSectionAt_801424A0(D_800EC2A0_player.posX, D_800EC2A0_player.posZ);
            if (D_80145430_floorSections[r].unk8 == 1) {
                switch (r) {
                default:
                    SpecterLand_Boss2_SetAnim_801406F8(2);
                    D_80144BE8_bossCtl.unk10 = 0xA;
                    break;
                case 1:
                    SpecterLand_Boss2_SetAnim_801406F8(4);
                    D_80144BE8_bossCtl.unk10 = 0x10;
                    break;
                case 2:
                    SpecterLand_Boss2_SetAnim_801406F8(3);
                    D_80144BE8_bossCtl.unk10 = 0x10;
                    break;
                }
                D_80144BE8_bossCtl.unkC = 2;
                Sound_PlaySE_800878D0(0x81);
                Sound_PlaySE_800878D0(0x82);
            } else {
                D_80144BE8_bossCtl.unkC = 0;
                D_80144BE8_bossCtl.unk10 = 0x5A;
            }
        }
        break;
    case 2:
        if (D_80144BE8_bossCtl.unk10 != 0 && --D_80144BE8_bossCtl.unk10 == 0) {
            SpecterLand_Boss2_FireBeam_8013E81C(o, 0);
        }
        if (D_80144BE8_bossCtl.unk6 == 0) {
            if (--D_80144BE8_bossCtl.unk21 != 0) {
                D_80144BE8_bossCtl.unkC = 1;
                SpecterLand_Boss2_SetAnim_801406F8(1);
                D_80144BE8_bossCtl.unk10 = 0x40;
                SpecterLand_Boss2_FixedPointBurst_8014081C();
            } else {
                D_80144BE8_bossCtl.unk10 = 0x1E;
                D_80144BE8_bossCtl.unkC = 3;
                SpecterLand_Boss2_SetAnim_801406F8(0);
            }
        }
        break;
    case 3:
        if (--D_80144BE8_bossCtl.unk10 == 0) {
            D_80144BE8_bossCtl.unkC = 4;
            SpecterLand_Boss2_SetAnim_801406F8(7);
        }
        break;
    case 4:
        if (D_80144BE8_bossCtl.unk6 == 0) {
            v18.vx = 0;
            v18.vy = -0x3300;
            v18.vz = 0xEB8;
            Effect_SpawnRings_800702E4(&v18, D_80143F18_attackCueRing, 1, 0, &o->unk60);
            D_80144BE8_bossCtl.unkC = 5;
            SpecterLand_Boss2_SetAnim_801406F8(5);
            SpecterLand_Boss2_FixedPointBurst_8014081C();
            D_80144BE8_bossCtl.unk10 = 0;
        }
        break;
    case 5:
        if (++D_80144BE8_bossCtl.unk10 == 0x96) {
            D_80144BE8_bossCtl.unkC = 6;
            SpecterLand_Boss2_SetAnim_801406F8(6);
        }
        if (D_80144BE8_bossCtl.unk10 >= 0x3D) {
            if (((RND() >> 8) & 3) == 0) {
                SpecterLand_Boss2_DronesAttack_8013F964();
            }
        }
        break;
    case 6:
        if (D_80144BE8_bossCtl.unk6 == 0) {
            D_80144BE8_bossCtl.unkC = 0;
            SpecterLand_Boss2_SetAnim_801406F8(0);
            D_80144BE8_bossCtl.unk10 = 0x78;
        }
        break;
    case 7:
        if (D_80144BE8_bossCtl.unk6 == 0) {
            D_80144BE8_bossCtl.unkC = 6;
            SpecterLand_Boss2_SetAnim_801406F8(6);
        }
        break;
    case 8:
    case 9:
        if (D_800EC2A0_player.posY >= -0x2FFF) {
            D_800EC2A0_player.posY = -0x3000;
        }
        if (--D_80144BE8_bossCtl.unk10 == 0) {
            D_800E6A7C[1] = 1;
            D_80144BE8_bossCtl.unkC = 0xA;
        }
        if (D_80144BE8_bossCtl.unk10 == 0xB2) {
            Sound_PlaySE_800878D0(0x94);
            Sound_PlaySE_800878D0(0x95);
        }
        if (D_80144BE8_bossCtl.unk10 >= 0x83) {
            v20.vx = o->unk24 + (((RND() >> 8) - 0x80) * 4);
            v20.vy = -0x3000 - (RND() >> 8) * 3;
            v20.vz = o->unk2C - (RND() >> 8);
            Effect_SpawnSmoke_8006D5A8(&v20);
            Effect_Spawn_80069918(7, &v20);
            if ((D_80144BE8_bossCtl.unk10 & 7) == 0) {
                Effect_Spawn_80069918(0x109, &v20);
            }
        }
        if (D_80144BE8_bossCtl.unk10 == 0xAA) {
            Sound_PlaySE_800878D0(0xBA);
            Effect_Explosion_8006B450((s16)o->unk24, -0x3100, (s16)o->unk2C);
        }
        if (D_80144BE8_bossCtl.unk10 == 0xA4) {
            Sound_PlaySE_800878D0(0xBA);
            SpecterLand_Boss2_ExplodeDrones_8013F9FC();
        }
        if (D_80144BE8_bossCtl.unk10 == 0xA0) {
            Sound_PlaySE_800878D0(0xBA);
            Effect_Explosion_8006B450((s16)o->unk24, -0x3400, (s16)o->unk2C);
        }
        if (D_80144BE8_bossCtl.unk10 == 0x8C) {
            func_800A3820(&v30, 0, 8);
            v30.vx = o->unk24;
            v30.vy = -0x3000;
            v30.vz = o->unk2C;
            v28 = v30;
            for (i = 0; i < 0x20; i++) {
                Effect_SpawnFrom_8006974C(0xCD, &v28, D_80143F00_fxScripts, 0);
            }
            Sound_PlaySE_800878D0(0xBA);
        }
        if ((u16)D_80144BE8_bossCtl.unk10 - 0x7D < 6U) {
            SpecterLand_Boss2_DrawScreenFlash_80142310(0xE6F0FF);
            D_80144BE8_bossCtl.unk20 = 1;
            D_80144BE8_bossCtl.unk22 = 0xDC;
            D_80144BE8_bossCtl.unkC = 9;
        }
        if (D_80144BE8_bossCtl.unk22 != 0) {
            c = D_80144BE8_bossCtl.unk22;
            SpecterLand_Boss2_DrawScreenFlash_80142310(((c >> 2) << 16) | ((c >> 1) << 8) | c);
            D_80144BE8_bossCtl.unk22 -= 4;
        }
        if (D_80144BE8_bossCtl.unk10 == 0x7C) {
            func_800A3820(&v38, 0, 8);
            v38.vx = o->unk24;
            v38.vy = -0x3000;
            v38.vz = o->unk2C;
            v30 = v38;
            for (i = 0; i < 0x1E; i++) {
                Effect_SpawnFrom_8006974C(0xCD, &v30, D_80143F00_fxScripts, 0);
            }
            SpecterLand_Boss2_SpawnShardBurst_8013D4A4(&v30);
            Effect_SpawnGlow_8006EDD8(&v30, 0, 0x800, 5);
            Effect_SpawnGlow_8006EDD8(&v30, 0, 0x400, 0xC);
            Effect_SpawnRings_800702E4(&v30, D_801442B4_deathRings + 0x54, 3, 0, 0);
            v30.vy = -0x3040;
            Effect_SpawnRings_800702E4(&v30, D_801442B4_deathRings, 1, 6, 0);
            v30.vy = -0x31A4;
            Effect_SpawnRings_800702E4(&v30, D_801442B4_deathRings, 1, 0xD, 0);
            v30.vy = -0x3320;
            Effect_SpawnRings_800702E4(&v30, D_801442B4_deathRings, 1, 0x16, 0);
            Sound_PlaySE_800878D0(0x6C);
            Sound_PlaySE_800878D0(0x82);
            Sound_PlaySE_800878D0(0xBA);
        }
        if ((u16)D_80144BE8_bossCtl.unk10 - 0x61 < 0x15U) {
            if ((D_80144BE8_bossCtl.unk10 & 7) == 0) {
                Sound_PlaySE_800878D0(0x6C);
            }
            if ((D_80144BE8_bossCtl.unk10 & 7) == 3) {
                Sound_PlaySE_800878D0(0xBA);
            }
        }
        if (D_80144BE8_bossCtl.unk10 >= 0x1F) {
            Camera_Shake_80048A20(2);
            SpecterLand_Boss2_RumbleMid_8013DA2C();
        } else {
            Camera_Shake_80048A20(0);
            SpecterLand_Boss2_RumbleWeak_8013DA04();
        }
        break;
    case 10:
        return;
    }
    o->unk5C = D_80144BE8_bossCtl.unk4;
    SpecterLand_Boss2_DrawCore_801420BC(o);
    o->unk28 = -0x3000;
    o->unk24 = 0;
    o->unk2C = 0x10B8;
    SpecterLand_Boss2_AdvanceAnim_80140738();
    if (D_80144BE8_bossCtl.unkD != 0) {
        D_80144BE8_bossCtl.unkD--;
    }
    if (D_80144BE8_bossCtl.unk1C != 0) {
        D_80144BE8_bossCtl.unk1C--;
    }
    D_80144BE8_bossCtl.unk12++;
    if (*(u16 *)((u8 *)&D_80144BE8_bossCtl + 0xC) == 5) {
        p = &D_80144A10_coreBox;
        if ((p->unk50 >> 28) == 0xB) {
            h = Collision_GetShape_800721D0(*(u16 *)&p->unk50 & 0xFFF);
            func_800A3820(&v28, 0, 8);
            v28.vx = p->unk24;
            v28.vy = p->unk28 - 0x80;
            v28.vz = p->unk2C;
            v20 = v28;
            if ((h->unk24 & 0xFF00) == 0xD00 || (h->unk24 & 0xFF00) == 0xF00) {
                D_80144BE8_bossCtl.unkD = 0x1E;
                Effect_Spawn_80069918(0x109, &v20);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x60);
                SpecterLand_Boss2_RumbleStrong_8013D9DC();
            } else {
                D_80144BE8_bossCtl.unkD = 0x3C;
                D_80144BE8_bossCtl.unkC = 7;
                SpecterLand_Boss2_SetAnim_801406F8(8);
                Effect_Spawn_80069918(0x105, &v20);
                Effect_SpawnGlow_8006EDD8(&v20, 0, 0x300, 0);
                SpecterLand_Boss2_SpawnShardBurst_8013D4A4(&v20);
                Camera_Shake_80048A20(1);
                func_800A3820(&v30, 0, 8);
                v30.vx = D_800EC2A0_player.posX - v20.vx;
                v30.vy = D_800EC2A0_player.posY - v20.vy;
                v30.vz = D_800EC2A0_player.posZ - v20.vz;
                v28 = v30;
                Effect_SpawnRings_800702E4(&v20, D_80144014_blastRing, 1, 0, &v28);
                Sound_PlaySE_800878D0(0x6C);
                Sound_PlaySE_800878D0(0x82);
                SpecterLand_Boss2_SetPaletteFlash_80140630(0x32);
                SpecterLand_Boss2_RumbleStrong_8013D9DC();
                if (--o->unk8E == 0) {
                    SpecterLand_Boss2_RestoreFloor_801423E8();
                    D_80144BE8_bossCtl.unkC = 8;
                    D_80144BE8_bossCtl.unk10 = 0xBE;
                    Player_SetMode_8007B3D4(0xE);
                }
            }
        }
    }
    if (D_80144BE8_bossCtl.unkC < 8) {
        SpecterLand_Boss2_UpdateDrones_8013FAA4();
        SpecterLand_Boss2_UpdateBeams_8013E8D4();
        SpecterLand_Boss2_UpdateMortars_8013F198();
        SpecterLand_Boss2_UpdateShards_8013D60C();
        SpecterLand_Boss2_UpdateChargeSparks_8013E22C();
        SpecterLand_Boss2_DrawZaps_8013E564();
        SpecterLand_Boss2_UpdateFloorSections_801425EC();
        SpecterLand_Boss2_UpdateFloorPieces_80142A48();
        SpecterLand_Boss2_UpdatePaletteCycle_8014063C();
        SpecterLand_Boss2_KnockbackPlayer_8013F598(o);
    }
}
