#include "ctx.h"
#include "room56boss.h"
#include "player.h"

typedef struct Hit {
    u8 pad[0x24];
    s16 unk24;
} Hit;

extern Room56BossPart D_80144978_phase2Body;
extern Room56BossPart D_80144A10_coreBox;
extern Room56BossCtl D_80144BE8_bossCtl;
extern Room56BossFloorSection D_80145430_floorSections[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7C_zako0AnimFrame[];
extern u8 D_80143F18_facingRing[];
extern u8 D_80143F00_effectScripts[];
extern u8 D_80144308_deathRings1[];
extern u8 D_801442B4_deathRings[];
extern u8 D_80144014_blastRing[];

extern void Camera_EndSlingshotAim_8004B530(void);
extern void SpecterLand_Room56Boss_SetAnim_801406F8(s32);
extern void SpecterLand_Room56Boss_SetPaletteFlash_80140630(s32);
extern void SpecterLand_Room56Boss_FixedPointBurst_8014081C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_DrawTexturedSphere_8006E614(SVECTOR *, s32, s32, s32);
extern void SpecterLand_Room56Boss_SpawnChargeSparks_8013E098(SVECTOR *);
extern s32 SpecterLand_Room56Boss_FloorSectionAt_801424A0(s16, s16);
extern void SpecterLand_Room56Boss_FireBeam_8013E81C(Room56BossPart *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void SpecterLand_Room56Boss_DronesAttack_8013F964(void);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void SpecterLand_Room56Boss_ExplodeDrones_8013F9FC(void);
extern void *memset(void *, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void SpecterLand_Room56Boss_DrawScreenFlash_80142310(s32);
extern void SpecterLand_Room56Boss_SpawnShardBurst_8013D4A4(SVECTOR *);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Room56Boss_RumbleMid_8013DA2C(void);
extern void SpecterLand_Room56Boss_RumbleWeak_8013DA04(void);
extern void SpecterLand_Room56Boss_DrawPhase2Body_801420BC(Room56BossPart *);
extern void SpecterLand_Room56Boss_AdvanceAnim_80140738(void);
extern Hit *Collision_GetShape_800721D0(s32);
extern void SpecterLand_Room56Boss_RumbleStrong_8013D9DC(void);
extern void SpecterLand_Room56Boss_RestoreFloor_801423E8(void);
extern void Player_SetMode_8007B3D4(s32);
extern void SpecterLand_Room56Boss_UpdateDrones_8013FAA4(void);
extern void SpecterLand_Room56Boss_UpdateBeams_8013E8D4(void);
extern void SpecterLand_Room56Boss_UpdateMortars_8013F198(void);
extern void SpecterLand_Room56Boss_UpdateShards_8013D60C(void);
extern void SpecterLand_Room56Boss_UpdateChargeSparks_8013E22C(void);
extern void SpecterLand_Room56Boss_DrawZaps_8013E564(void);
extern void SpecterLand_Room56Boss_UpdateFloorSections_801425EC(void);
extern void SpecterLand_Room56Boss_UpdateFloorPieces_80142A48(void);
extern void SpecterLand_Room56Boss_UpdatePaletteCycle_8014063C(void);
extern void SpecterLand_Room56Boss_KnockbackPlayer_8013F598(Room56BossPart *);

#define RGB(x) ((u8)(x) << 16 | (u8)(x) << 8 | (u8)(x))
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Phase 2: the phase-2 body (D_80144978_phase2Body, model 7) charges and fires one beam, or two once it has fewer than 2 hits left, with the anim FloorSectionAt picks from Spike's x/z, but only while that floor section is intact (else it waits 0x5A frames); a boss beam that ends calls BreakFloorAt where its head is. In state 5 the chest orb is open (seen in the running game), and 3 attack hits (hit data not 0xD00/0xF00) on its box D_80144A10_coreBox start the death sequence, which sets D_800E6A7E_zako0Status = 1 after 0xBE frames. Room 0x56's mechanism (bns.0B7000) then plays in-stage cutscene 11 and calls Game_Transition(0x12) (stage clear).
void SpecterLand_Room56Boss_UpdatePhase2_80142C40(void) {
    Room56BossPart *o;
    Room56BossPart *p;
    Hit *h;
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    SVECTOR v30;
    SVECTOR v38;
    s32 r;
    s32 i;
    u8 c;

    o = &D_80144978_phase2Body;
    if (o->hp == 0) {
        Camera_EndSlingshotAim_8004B530();
    }

    switch (D_80144BE8_bossCtl.state) {
    case 0:
        SpecterLand_Room56Boss_SetAnim_801406F8(0);

        if (D_80144BE8_bossCtl.timer == 0 || --D_80144BE8_bossCtl.timer == 0) {
            D_80144BE8_bossCtl.state = 1;
            SpecterLand_Room56Boss_SetAnim_801406F8(1);
            D_80144BE8_bossCtl.timer = 0x40;
            D_80144BE8_bossCtl.beamsLeft = (o->hp < 2) ? 2 : 1;
            SpecterLand_Room56Boss_SetPaletteFlash_80140630(0x32);
            SpecterLand_Room56Boss_FixedPointBurst_8014081C();
            Sound_PlaySE_800878D0(0x92);
        }
        break;
    case 1:
        if (D_80144BE8_bossCtl.timer != 0) {
            Effect_DrawTexturedSphere_8006E614(&o->tip, D_80144BE8_bossCtl.timer * 24, 3, RGB(0x40 - D_80144BE8_bossCtl.timer));

            if ((D_80144BE8_bossCtl.timer & 7) == 0) {
                SpecterLand_Room56Boss_SpawnChargeSparks_8013E098(&o->tip);
            }

            D_80144BE8_bossCtl.timer--;
        }

        if (D_80144BE8_bossCtl.animPlaying == 0) {
            r = SpecterLand_Room56Boss_FloorSectionAt_801424A0(D_800EC2A0_player.posX, D_800EC2A0_player.posZ);
            if (D_80145430_floorSections[r].state == 1) {
                switch (r) {
                default:
                    SpecterLand_Room56Boss_SetAnim_801406F8(2);
                    D_80144BE8_bossCtl.timer = 0xA;
                    break;
                case 1:
                    SpecterLand_Room56Boss_SetAnim_801406F8(4);
                    D_80144BE8_bossCtl.timer = 0x10;
                    break;
                case 2:
                    SpecterLand_Room56Boss_SetAnim_801406F8(3);
                    D_80144BE8_bossCtl.timer = 0x10;
                    break;
                }

                D_80144BE8_bossCtl.state = 2;
                Sound_PlaySE_800878D0(0x81);
                Sound_PlaySE_800878D0(0x82);
            } else {
                D_80144BE8_bossCtl.state = 0;
                D_80144BE8_bossCtl.timer = 0x5A;
            }
        }
        break;
    case 2:
        if (D_80144BE8_bossCtl.timer != 0 && --D_80144BE8_bossCtl.timer == 0) {
            SpecterLand_Room56Boss_FireBeam_8013E81C(o, 0);
        }

        if (D_80144BE8_bossCtl.animPlaying == 0) {
            if (--D_80144BE8_bossCtl.beamsLeft != 0) {
                D_80144BE8_bossCtl.state = 1;
                SpecterLand_Room56Boss_SetAnim_801406F8(1);
                D_80144BE8_bossCtl.timer = 0x40;
                SpecterLand_Room56Boss_FixedPointBurst_8014081C();
            } else {
                D_80144BE8_bossCtl.timer = 0x1E;
                D_80144BE8_bossCtl.state = 3;
                SpecterLand_Room56Boss_SetAnim_801406F8(0);
            }
        }
        break;
    case 3:
        if (--D_80144BE8_bossCtl.timer == 0) {
            D_80144BE8_bossCtl.state = 4;
            SpecterLand_Room56Boss_SetAnim_801406F8(7);
        }
        break;
    case 4:
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            v18.vx = 0;
            v18.vy = -0x3300;
            v18.vz = 0xEB8;
            Effect_SpawnRings_800702E4(&v18, D_80143F18_facingRing, 1, 0, &o->dir);
            D_80144BE8_bossCtl.state = 5;
            SpecterLand_Room56Boss_SetAnim_801406F8(5);
            SpecterLand_Room56Boss_FixedPointBurst_8014081C();
            D_80144BE8_bossCtl.timer = 0;
        }
        break;
    case 5:
        if (++D_80144BE8_bossCtl.timer == 0x96) {
            D_80144BE8_bossCtl.state = 6;
            SpecterLand_Room56Boss_SetAnim_801406F8(6);
        }

        if (D_80144BE8_bossCtl.timer >= 0x3D) {
            if (((RND() >> 8) & 3) == 0) {
                SpecterLand_Room56Boss_DronesAttack_8013F964();
            }
        }
        break;
    case 6:
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            D_80144BE8_bossCtl.state = 0;
            SpecterLand_Room56Boss_SetAnim_801406F8(0);
            D_80144BE8_bossCtl.timer = 0x78;
        }
        break;
    case 7:
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            D_80144BE8_bossCtl.state = 6;
            SpecterLand_Room56Boss_SetAnim_801406F8(6);
        }
        break;
    case 8:
    case 9:
        if (D_800EC2A0_player.posY >= -0x2FFF) {
            D_800EC2A0_player.posY = -0x3000;
        }

        if (--D_80144BE8_bossCtl.timer == 0) {
            D_800E6A7C_zako0AnimFrame[1] = 1;
            D_80144BE8_bossCtl.state = 0xA;
        }

        if (D_80144BE8_bossCtl.timer == 0xB2) {
            Sound_PlaySE_800878D0(0x94);
            Sound_PlaySE_800878D0(0x95);
        }

        if (D_80144BE8_bossCtl.timer >= 0x83) {
            v20.vx = o->posX + (((RND() >> 8) - 0x80) * 4);
            v20.vy = -0x3000 - (RND() >> 8) * 3;
            v20.vz = o->posZ - (RND() >> 8);
            Effect_SpawnPuff_8006D5A8(&v20);
            Effect_Spawn_80069918(7, &v20);

            if ((D_80144BE8_bossCtl.timer & 7) == 0) {
                Effect_Spawn_80069918(0x109, &v20);
            }
        }

        if (D_80144BE8_bossCtl.timer == 0xAA) {
            Sound_PlaySE_800878D0(0xBA);
            Effect_Explosion_8006B450((s16)o->posX, -0x3100, (s16)o->posZ);
        }

        if (D_80144BE8_bossCtl.timer == 0xA4) {
            Sound_PlaySE_800878D0(0xBA);
            SpecterLand_Room56Boss_ExplodeDrones_8013F9FC();
        }

        if (D_80144BE8_bossCtl.timer == 0xA0) {
            Sound_PlaySE_800878D0(0xBA);
            Effect_Explosion_8006B450((s16)o->posX, -0x3400, (s16)o->posZ);
        }

        if (D_80144BE8_bossCtl.timer == 0x8C) {
            memset(&v30, 0, 8);
            v30.vx = o->posX;
            v30.vy = -0x3000;
            v30.vz = o->posZ;
            v28 = v30;

            for (i = 0; i < 0x20; i++) {
                Effect_SpawnFrom_8006974C(0xCD, &v28, D_80143F00_effectScripts, 0);
            }

            Sound_PlaySE_800878D0(0xBA);
        }

        if ((u16)D_80144BE8_bossCtl.timer - 0x7D < 6U) {
            SpecterLand_Room56Boss_DrawScreenFlash_80142310(0xE6F0FF);
            D_80144BE8_bossCtl.phase2BodyGone = 1;
            D_80144BE8_bossCtl.screenFlash = 0xDC;
            D_80144BE8_bossCtl.state = 9;
        }

        if (D_80144BE8_bossCtl.screenFlash != 0) {
            c = D_80144BE8_bossCtl.screenFlash;
            SpecterLand_Room56Boss_DrawScreenFlash_80142310(((c >> 2) << 16) | ((c >> 1) << 8) | c);
            D_80144BE8_bossCtl.screenFlash -= 4;
        }

        if (D_80144BE8_bossCtl.timer == 0x7C) {
            memset(&v38, 0, 8);
            v38.vx = o->posX;
            v38.vy = -0x3000;
            v38.vz = o->posZ;
            v30 = v38;

            for (i = 0; i < 0x1E; i++) {
                Effect_SpawnFrom_8006974C(0xCD, &v30, D_80143F00_effectScripts, 0);
            }

            SpecterLand_Room56Boss_SpawnShardBurst_8013D4A4(&v30);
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

        if ((u16)D_80144BE8_bossCtl.timer - 0x61 < 0x15U) {
            if ((D_80144BE8_bossCtl.timer & 7) == 0) {
                Sound_PlaySE_800878D0(0x6C);
            }

            if ((D_80144BE8_bossCtl.timer & 7) == 3) {
                Sound_PlaySE_800878D0(0xBA);
            }
        }

        if (D_80144BE8_bossCtl.timer >= 0x1F) {
            Camera_Shake_80048A20(2);
            SpecterLand_Room56Boss_RumbleMid_8013DA2C();
        } else {
            Camera_Shake_80048A20(0);
            SpecterLand_Room56Boss_RumbleWeak_8013DA04();
        }
        break;
    case 10:
        return;
    }

    o->animFrame = D_80144BE8_bossCtl.animFrame;
    SpecterLand_Room56Boss_DrawPhase2Body_801420BC(o);
    o->posY = -0x3000;
    o->posX = 0;
    o->posZ = 0x10B8;
    SpecterLand_Room56Boss_AdvanceAnim_80140738();

    if (D_80144BE8_bossCtl.hitTimer != 0) {
        D_80144BE8_bossCtl.hitTimer--;
    }

    if (D_80144BE8_bossCtl.flashTimer != 0) {
        D_80144BE8_bossCtl.flashTimer--;
    }

    D_80144BE8_bossCtl.frameCount++;
    // state 5 and hitTimer 0, read as one halfword
    if (*(u16 *)&D_80144BE8_bossCtl.state == 5) {
        p = &D_80144A10_coreBox;
        if ((p->contact >> 28) == 0xB) {
            h = Collision_GetShape_800721D0(*(u16 *)&p->contact & 0xFFF);
            memset(&v28, 0, 8);
            v28.vx = p->posX;
            v28.vy = p->posY - 0x80;
            v28.vz = p->posZ;
            v20 = v28;

            if ((h->unk24 & 0xFF00) == 0xD00 || (h->unk24 & 0xFF00) == 0xF00) {
                D_80144BE8_bossCtl.hitTimer = 0x1E;
                Effect_Spawn_80069918(0x109, &v20);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x60);
                SpecterLand_Room56Boss_RumbleStrong_8013D9DC();
            } else {
                D_80144BE8_bossCtl.hitTimer = 0x3C;
                D_80144BE8_bossCtl.state = 7;
                SpecterLand_Room56Boss_SetAnim_801406F8(8);
                Effect_Spawn_80069918(0x105, &v20);
                Effect_SpawnGlow_8006EDD8(&v20, 0, 0x300, 0);
                SpecterLand_Room56Boss_SpawnShardBurst_8013D4A4(&v20);
                Camera_Shake_80048A20(1);
                memset(&v30, 0, 8);
                v30.vx = D_800EC2A0_player.posX - v20.vx;
                v30.vy = D_800EC2A0_player.posY - v20.vy;
                v30.vz = D_800EC2A0_player.posZ - v20.vz;
                v28 = v30;
                Effect_SpawnRings_800702E4(&v20, D_80144014_blastRing, 1, 0, &v28);
                Sound_PlaySE_800878D0(0x6C);
                Sound_PlaySE_800878D0(0x82);
                SpecterLand_Room56Boss_SetPaletteFlash_80140630(0x32);
                SpecterLand_Room56Boss_RumbleStrong_8013D9DC();

                if (--o->hp == 0) {
                    SpecterLand_Room56Boss_RestoreFloor_801423E8();
                    D_80144BE8_bossCtl.state = 8;
                    D_80144BE8_bossCtl.timer = 0xBE;
                    Player_SetMode_8007B3D4(0xE);
                }
            }
        }
    }

    if (D_80144BE8_bossCtl.state < 8) {
        SpecterLand_Room56Boss_UpdateDrones_8013FAA4();
        SpecterLand_Room56Boss_UpdateBeams_8013E8D4();
        SpecterLand_Room56Boss_UpdateMortars_8013F198();
        SpecterLand_Room56Boss_UpdateShards_8013D60C();
        SpecterLand_Room56Boss_UpdateChargeSparks_8013E22C();
        SpecterLand_Room56Boss_DrawZaps_8013E564();
        SpecterLand_Room56Boss_UpdateFloorSections_801425EC();
        SpecterLand_Room56Boss_UpdateFloorPieces_80142A48();
        SpecterLand_Room56Boss_UpdatePaletteCycle_8014063C();
        SpecterLand_Room56Boss_KnockbackPlayer_8013F598(o);
    }
}
