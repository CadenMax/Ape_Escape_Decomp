#include "ctx.h"
#include "specterboss2.h"
#include "player.h"

typedef struct Hit {
    u8 pad[0x24];
    s16 unk24;
} Hit;

extern Boss2Ctl D_80144BE8_bossCtl;
extern s16 D_80144BF8_stateTimer;
extern u8 D_80144BEE_animBusy;
extern Boss2Part D_80144460_bossParts[];
extern Boss2TipBox D_80144888_armTipBoxes[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s16 D_801444A4_bodyRadius;
extern u8 D_80144378_armSparkChunks[];
extern u8 D_80144164_slamRing[];
extern u8 D_8014436C_slamChunks[];
extern u8 D_801440BC_partLandRing[];
extern u8 D_80144014_blastRing[];
extern u8 D_80143F00_fxScripts[];

extern void SpecterLand_Boss2_UpdatePhase2_80142C40(void);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Boss2_ReturnToIdle_801408AC(s32, s32);
extern void SpecterLand_Boss2_DronesAppear_8013F930(void);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Boss2_SetAnim_801406F8(s32);
extern void SpecterLand_Boss2_SelectArm_801407B4(s32);
extern void SpecterLand_Boss2_SetPaletteFlash_80140630(s32);
extern void SpecterLand_Boss2_StartDroneAttack_8014092C(void);
extern void SpecterLand_Boss2_FixedPointBurst_8014081C(void);
extern void SpecterLand_Boss2_CopyClutRowBD_80140498(s32);
extern void SpecterLand_Boss2_DronesAttack_8013F964(void);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);
extern void Effect_SpawnRingsStep_80070190(SVECTOR *, void *, s32, s32, s32, s32);
extern void SpecterLand_Boss2_SpawnShardBurst_8013D4A4(SVECTOR *);
extern void SpecterLand_Boss2_RumbleStrong_8013D9DC(void);
extern void SpecterLand_Boss2_RumbleWeak_8013DA04(void);
extern void SpecterLand_Boss2_FireBeam_8013E81C(Boss2Part *, s32);
extern void SpecterLand_Boss2_ExposeArm_801409AC(void);
extern void Effect_DrawTexturedSphere_8006E614(SVECTOR *, s32, s32, s32);
extern void SpecterLand_Boss2_SpawnZap_8013E4D0(SVECTOR *, SVECTOR *);
extern void SpecterLand_Boss2_LaunchMortar_8013F0A4(Boss2Part *);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void *func_800A3820(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void SpecterLand_Boss2_DetachPart_8013F78C(Boss2Part *, s16, s16, s16);
extern void SpecterLand_Boss2_BindPartModel_8013D000(s32, Boss2Part *, u8 *);
extern void SpecterLand_Boss2_StartPhase2_80141F70(void);
extern void SpecterLand_Boss2_AdvanceAnim_80140738(void);
extern void SpecterLand_Boss2_UpdatePart_8013DD44(Boss2Part *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Items_Drop_80083B78(s32, SVECTOR *, s32, s32);
extern void func_80030BF0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern Hit *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void Collision_Remove_80072078(s32 *);
extern void SpecterLand_Boss2_UpdateDrones_8013FAA4(void);
extern void SpecterLand_Boss2_UpdateBeams_8013E8D4(void);
extern void SpecterLand_Boss2_UpdateMortars_8013F198(void);
extern void SpecterLand_Boss2_UpdateShards_8013D60C(void);
extern void SpecterLand_Boss2_UpdateChargeSparks_8013E22C(void);
extern void SpecterLand_Boss2_DrawZaps_8013E564(void);
extern void SpecterLand_Boss2_UpdatePaletteCycle_8014063C(void);
extern void SpecterLand_Boss2_KnockbackPlayer_8013F598(Boss2Part *);

#define RGB(x) ((u8)(x) << 16 | (u8)(x) << 8 | (u8)(x))
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Phase 1: a 7-part body whose two arms (parts 3/4) fire beams, launch mortars and slam; each arm tip takes 2 attack hits, only while exposed (states 10/11). With both arms gone the body explodes into phase 2 (SpecterLand_Boss2_UpdatePhase2).
void SpecterLand_Boss2_Update_80140A60(void) {
    SVECTOR s18;
    SVECTOR s20;
    SVECTOR s28;
    SVECTOR s30;
    SVECTOR s38;
    SVECTOR *v;
    Boss2Part *o;
    Boss2Part *p0;
    Boss2Ctl *c;
    Boss2Part *a6;
    Boss2Part *a7;
    Boss2TipBox *q;
    SVECTOR *pv;
    SVECTOR *pv6;
    SVECTOR *pv7;
    Hit *h;
    s32 i;
    s32 j;
    s32 n;
    s32 k2;
    u8 k;
    u8 prev;
    s16 t;

    v = (SVECTOR *)0x1F800000;
    if (D_80144BE8_bossCtl.phase == 1) {
        if (D_80144BE8_bossCtl.dormant == 0) {
            SpecterLand_Boss2_UpdatePhase2_80142C40();
        }
        return;
    }
    switch (D_80144BE8_bossCtl.state) {
    case 1:
        if (++D_80144BE8_bossCtl.timer < 0x30 && (*(volatile u16 *)&D_80144BE8_bossCtl.timer & 7) == 0) {
            Sound_PlaySE_800878D0(0x6A);
        }
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            SpecterLand_Boss2_ReturnToIdle_801408AC(0x1E, 0xA);
        }
        if (D_80144BE8_bossCtl.timer == 0x32) {
            SpecterLand_Boss2_DronesAppear_8013F930();
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0xC);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 0:
        SpecterLand_Boss2_SetAnim_801406F8(0);
        if (D_80144BE8_bossCtl.dormant == 0 && --D_80144BE8_bossCtl.timer == 0) {
            c = &D_80144BE8_bossCtl;
            prev = c->lastAttack;
            for (n = 0x40; n > 0; n--) {
                k = (RND() >> 8) & 3;
                if (prev != k) {
                    break;
                }
            }
            SpecterLand_Boss2_SelectArm_801407B4(c->arm ^ 1);
            if ((D_80144460_bossParts[3].attach != 1 || D_80144460_bossParts[4].attach != 1) && k == 2) {
                k = 0;
            }
            D_80144BE8_bossCtl.lastAttack = k;
            D_80144BE8_bossCtl.itemDropped = 0;
            SpecterLand_Boss2_SetPaletteFlash_80140630(0x1E);
            switch (k) {
            case 0:
                SpecterLand_Boss2_SetAnim_801406F8(D_80144BE8_bossCtl.arm + 3);
                D_80144BE8_bossCtl.state = 4;
                Sound_PlaySE_800878D0(0x74);
                Sound_PlaySE_800878D0(0x8E);
                break;
            case 1:
                SpecterLand_Boss2_SetAnim_801406F8(D_80144BE8_bossCtl.arm + 5);
                D_80144BE8_bossCtl.animHold = 1;
                D_80144BE8_bossCtl.state = 6;
                D_80144BE8_bossCtl.timer = 0;
                Sound_PlaySE_800878D0(0x74);
                Sound_PlaySE_800878D0(0x8E);
                break;
            case 2:
                SpecterLand_Boss2_SetAnim_801406F8(2);
                D_80144BE8_bossCtl.state = 3;
                Sound_PlaySE_800878D0(0x82);
                break;
            case 3:
                SpecterLand_Boss2_StartDroneAttack_8014092C();
                D_80144BE8_bossCtl.timer = 0;
                break;
            }
            if ((RND() >> 8) & 1) {
                SpecterLand_Boss2_FixedPointBurst_8014081C();
            }
            SpecterLand_Boss2_CopyClutRowBD_80140498(2);
        }
        break;
    case 2:
        D_80144BE8_bossCtl.timer++;
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            SpecterLand_Boss2_ReturnToIdle_801408AC(0x46, 0x1E);
        }
        if (D_80144BE8_bossCtl.timer < 0x30 && (*(volatile u16 *)&D_80144BE8_bossCtl.timer & 7) == 0) {
            Sound_PlaySE_800878D0(0x6A);
        }
        if (D_80144BF8_stateTimer == 0x1E) {
            SpecterLand_Boss2_DronesAttack_8013F964();
        }
        break;
    case 3:
        if (++D_80144BE8_bossCtl.timer < 0x2D) {
            for (i = 0; i < 2; i++) {
                *v = D_80144460_bossParts[i + 3].tip;
                Effect_Spawn_80069918(6, v);
                if (((RND() >> 8) & 3) == 0) {
                    Effect_SpawnChunks_80070310(v, D_80144378_armSparkChunks);
                }
            }
        } else if (D_80144BE8_bossCtl.timer == 0x2D) {
            for (j = 0; j < 2; j++) {
                *v = D_80144460_bossParts[j + 3].tip;
                v->vy = -0x3010;
                Effect_SpawnRingsStep_80070190(v, D_80144164_slamRing, 2, 1, 2, 0);
                v->vy += 0x80;
                Effect_SpawnChunks_80070310(v, D_8014436C_slamChunks);
            }
            for (j = 0; j < 0x30; j++) {
                v->vx = ((RND() >> 8) - 0x7F) << 4;
                v->vy = -0x3000;
                v->vz = 0xEB8 - ((RND() >> 5) & 0x7F8);
                Effect_Spawn_80069918(6, v);
            }
            v->vy = -0x3000;
            v->vx = 0;
            v->vz = 0xADC;
            SpecterLand_Boss2_SpawnShardBurst_8013D4A4(v);
            Camera_Shake_80048A20(2);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
            Sound_PlaySE_800878D0(0x60);
            SpecterLand_Boss2_RumbleStrong_8013D9DC();
        }
        if (D_80144BE8_bossCtl.timer >= 0x35) {
            SpecterLand_Boss2_RumbleWeak_8013DA04();
        }
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            SpecterLand_Boss2_ReturnToIdle_801408AC(0x28, 0x14);
        }
        break;
    case 4:
        D_80144BE8_bossCtl.animHold = 1;
        if ((u16)RND() >> 8 < 0x20) {
            SpecterLand_Boss2_FireBeam_8013E81C(D_80144BE8_bossCtl.armPart, 0);
        }
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            SpecterLand_Boss2_ExposeArm_801409AC();
        }
        break;
    case 6:
        a6 = D_80144BE8_bossCtl.armPart;
        D_80144BE8_bossCtl.timer++;
        pv6 = &a6->tip;
        if (D_80144BE8_bossCtl.timer & 1) {
            { u8 cc = D_80144BE8_bossCtl.timer * 2 + 0x20; Effect_DrawTexturedSphere_8006E614(pv6, D_80144BE8_bossCtl.timer * 24, 5, (cc << 16) | (cc << 8) | cc); }
        }
        if (!(D_80144BE8_bossCtl.timer & 1)) {
            v->vx = pv6->vx + (((u16)RND() >> 8) - 0x80) * 16;
            v->vy = pv6->vy + (((u16)RND() >> 8) - 0x80) * 16;
            v->vz = pv6->vz + (((u16)RND() >> 8) - 0x80) * 16;
            SpecterLand_Boss2_SpawnZap_8013E4D0(v, pv6);
            D_80144BE8_bossCtl.flashKind = 1;
            D_80144BE8_bossCtl.flashTimer = ((RND() >> 8) & 7) + 9;
        }
        if (!(D_80144BE8_bossCtl.timer & 1)) {
            Sound_PlaySE_800878D0(0x58);
        }
        if (D_80144BE8_bossCtl.animPlaying == 0) {
            D_80144BE8_bossCtl.state = 7;
            D_80144BE8_bossCtl.timer = (((RND() >> 8) & 3) + 4) * 4;
        }
        break;
    case 7:
        D_80144BE8_bossCtl.timer--;
        a7 = D_80144BE8_bossCtl.armPart;
        pv7 = &a7->tip;
        if ((D_80144BE8_bossCtl.timer & 3) == 0) {
            SpecterLand_Boss2_LaunchMortar_8013F0A4(a7);
            D_80144BE8_bossCtl.shakeVel = -0x18;
            D_80144BE8_bossCtl.shake = -0x18;
            D_80144BE8_bossCtl.shakeAxis = 1;
            v->vx = pv7->vx + (((u16)RND() >> 8) - 0x80) * 4;
            v->vy = pv7->vy + (((u16)RND() >> 8) - 0x80) * 4;
            v->vz = pv7->vz + (((u16)RND() >> 8) - 0x80) * 4;
            SpecterLand_Boss2_SpawnZap_8013E4D0(v, pv7);
            Sound_PlaySE_800878D0(0x77);
        }
        if (D_80144BE8_bossCtl.timer == 0) {
            D_80144BE8_bossCtl.state = 8;
            SpecterLand_Boss2_SetAnim_801406F8(D_80144BE8_bossCtl.arm + 7);
            D_80144BE8_bossCtl.animHold = 1;
        }
        break;
    case 8:
        if (D_80144BEE_animBusy == 0) {
            SpecterLand_Boss2_ReturnToIdle_801408AC(0x1E, 0x3C);
        }
        break;
    case 10:
        if (--D_80144BE8_bossCtl.timer == 0x43) {
            SpecterLand_Boss2_CopyClutRowBD_80140498(0);
        }
        if (D_80144BE8_bossCtl.timer == 0x14) {
            SpecterLand_Boss2_FixedPointBurst_8014081C();
        }
        if (D_80144BE8_bossCtl.timer == 0) {
            SpecterLand_Boss2_SetAnim_801406F8(D_80144BE8_bossCtl.arm + 0xD);
            D_80144BE8_bossCtl.state = 0xB;
            SpecterLand_Boss2_CopyClutRowBD_80140498(1);
        }
        break;
    case 11:
        if (D_80144BEE_animBusy == 0) {
            SpecterLand_Boss2_ReturnToIdle_801408AC(0x1E, 0x3C);
        }
        break;
    case 12:
        if (D_80144BE8_bossCtl.animPlaying == 0 && D_80144BE8_bossCtl.hitTimer == 0) {
            SpecterLand_Boss2_ReturnToIdle_801408AC(0x3C, 0x3C);
        }
        break;
    case 13:
        if (--D_80144BE8_bossCtl.timer == 0) {
            s18.vy = -0x3300;
            s18.vx = 0;
            s18.vz = 0xEB8;
            Effect_Spawn_80069918(0x105, &s18);
            Effect_SpawnGlow_8006EDD8(&s18, 0, 0x3E8, 0);
            SpecterLand_Boss2_SpawnShardBurst_8013D4A4(&s18);
            Camera_Shake_80048A20(1);
            func_800A3820(&s28, 0, 8);
            s28.vx = D_800EC2A0_player.posX - s18.vx;
            s28.vy = D_800EC2A0_player.posY - s18.vy;
            s28.vz = D_800EC2A0_player.posZ - s18.vz;
            s20 = s28;
            Effect_SpawnRings_800702E4(&s18, D_80144014_blastRing, 1, 0, &s20);
            Sound_PlaySE_800878D0(0x82);
            Sound_PlaySE_800878D0(0xBA);
            SpecterLand_Boss2_DetachPart_8013F78C(&D_80144460_bossParts[1], 0x1E, -0x94, -0x1E);
            SpecterLand_Boss2_DetachPart_8013F78C(&D_80144460_bossParts[2], -0x19, -0x41, -0x28);
            SpecterLand_Boss2_DetachPart_8013F78C(&D_80144460_bossParts[5], 0x1C, -0x6E, -0x3C);
            SpecterLand_Boss2_DetachPart_8013F78C(&D_80144460_bossParts[6], -0x24, -0x50, -0xC);
            Sound_PlaySE_800878D0(0x79);
            D_80144BE8_bossCtl.timer = 0x3C;
            D_80144BE8_bossCtl.state = 0xE;
            p0 = D_80144460_bossParts;
            SpecterLand_Boss2_BindPartModel_8013D000(7, p0, (u8 *)&p0->animTable);
            D_80144BE8_bossCtl.animTable = p0->animTable;
            D_80144BE8_bossCtl.animFrame = D_80144BE8_bossCtl.animTable->start;
            D_80144BE8_bossCtl.animHold = 0;
            SpecterLand_Boss2_RumbleStrong_8013D9DC();
        }
        break;
    case 14:
        if (--D_80144BE8_bossCtl.timer == 0) {
            s28.vy = -0x3370;
            s28.vx = 0;
            s28.vz = 0xEB8;
            Effect_Spawn_80069918(0x105, &s28);
            Effect_SpawnGlow_8006EDD8(&s28, 0, 0x640, 0);
            SpecterLand_Boss2_SpawnShardBurst_8013D4A4(&s28);
            Effect_Spawn_80069918(0x109, &s28);
            Camera_Shake_80048A20(2);
            SpecterLand_Boss2_RumbleStrong_8013D9DC();
            func_800A3820(&s38, 0, 8);
            s38.vx = D_800EC2A0_player.posX - s28.vx;
            s38.vy = D_800EC2A0_player.posY - s28.vy;
            s38.vz = D_800EC2A0_player.posZ - s28.vz;
            s30 = s38;
            Effect_SpawnRings_800702E4(&s28, D_80144014_blastRing, 1, 0, &s30);
            Sound_PlaySE_800878D0(0x82);
            Sound_PlaySE_800878D0(0xBA);
            D_801444A4_bodyRadius = 0xC8;
            SpecterLand_Boss2_StartPhase2_80141F70();
        }
        break;
    }
    SpecterLand_Boss2_AdvanceAnim_80140738();
    for (i = 0, o = D_80144460_bossParts; i < 7; i++, o++) {
        o->animFrame = D_80144BE8_bossCtl.animFrame;
        if (i == 0) {
            SpecterLand_Boss2_UpdatePart_8013DD44(o);
            o->posY = -0x3000;
            o->posX = 0;
            o->posZ = 0x10B8;
            continue;
        }
        if (o->attach == 2) {
            o->animFrame = 2;
            o->posX += o->velX;
            o->posY += o->velY;
            o->posZ += o->velZ;
            o->velY += 0xB;
            Effect_Spawn_80069918(6, &o->base);
            if (D_80144BE8_bossCtl.frameCount & 1) {
                Effect_SpawnFrom_8006974C(0xCD, &o->base, D_80143F00_fxScripts, 0);
            }
            if (o->velY > 0 && o->posY >= -0x2DFF) {
                o->attach = 0;
                *v = o->tip;
                v->vy = -0x3010;
                if ((u32)(i - 3) < 2) {
                    for (j = 0; j < 3; j++) {
                        Items_Drop_80083B78(1, v, 3, 0);
                    }
                    for (j = 0; j < 2; j++) {
                        Items_Drop_80083B78(3, v, 3, 0);
                    }
                    Items_Drop_80083B78(5, v, 3, 0);
                }
                SpecterLand_Boss2_SpawnShardBurst_8013D4A4(v);
                v->vy -= ((u16)RND() >> 9) + 0x60;
                Effect_SpawnRings_800702E4(v, D_801440BC_partLandRing, 1, (RND() >> 8) & 7, 0);
                v->vy -= 0x60;
                Effect_SpawnRings_800702E4(v, D_801440BC_partLandRing - 0x54, 2, (RND() >> 8) & 3, 0);
                Effect_SpawnGlow_8006EDD8(v, 0, 0x578, 0);
                Effect_Spawn_80069918(0x109, &o->base);
                for (j = 0; j < 0xF; j++) {
                    Effect_SpawnFrom_8006974C(0xCD, v, D_80143F00_fxScripts, 0);
                }
                Camera_Shake_80048A20(2);
                Sound_PlaySE_800878D0(0xBA);
                SpecterLand_Boss2_RumbleStrong_8013D9DC();
                if ((u32)(D_80144BE8_bossCtl.state - 0xD) >= 2 && D_80144460_bossParts[3].attach == 0 && D_80144460_bossParts[4].attach == 0) {
                    D_80144BE8_bossCtl.state = 0xD;
                    D_80144BE8_bossCtl.timer = 0x1E;
                }
            }
            v->vx = 0xB;
            v->vy = 0;
            v->vz = 0;
            func_80030BF0(v, (MATRIX *)(v + 1));
            func_800300D0((MATRIX *)(v + 1), &o->dir, &o->dir);
            pv = &o->dir;
            func_80030200(pv, pv);
            o->fallFrames++;
        }
        if (o->attach == 1) {
            o->posY = -0x3000;
            o->posX = 0;
            o->posZ = 0x10B8;
        }
        if (o->attach != 0) {
            SpecterLand_Boss2_UpdatePart_8013DD44(o);
        }
    }
    for (i = 0, q = D_80144888_armTipBoxes, o = &D_80144460_bossParts[3]; i < 2; i++, o++, q++) {
        if (o->attach != 1) {
            s18.vx = q->stump.vx + (((u16)RND() >> 8) + 0xFF80);
            s18.vy = q->stump.vy + (((u16)RND() >> 8) + 0xFF80);
            s18.vz = q->stump.vz + (((u16)RND() >> 8) + 0xFF80);
            if (((RND() >> 8) & 7) == 0) {
                SpecterLand_Boss2_SpawnZap_8013E4D0(&s18, &q->stump);
            }
            if (!((RND() >> 8) & 1)) {
                Effect_Spawn_80069918(7, &s18);
                Effect_Spawn_80069918(0x31, &s18);
            }
            if (D_80144BE8_bossCtl.frameCount & 1) {
                Effect_DrawTexturedSphere_8006E614(&q->stump, ((u16)RND() >> 9) | 0x80, 0, 0x303030);
            }
        }
        if (o->hp != 0 && D_80144BE8_bossCtl.hitTimer == 0) {
            q->posX = o->tip.vx;
            q->posY = o->tip.vy + 0x50;
            q->posZ = o->tip.vz;
            if ((q->contact >> 28) == 0xB) {
                h = Collision_GetShape_800721D0(*(u16 *)&q->contact & 0xFFF);
                k2 = Collision_GetType_80072214(*(u16 *)&o->contact & 0xFFF);
                if (o != D_80144BE8_bossCtl.armPart || (h->unk24 & 0xFF00) == 0xD00 || (h->unk24 & 0xFF00) == 0xF00
                    || (u32)(D_80144BE8_bossCtl.state - 0xA) >= 2 || k2 != 1) {
                    D_80144BE8_bossCtl.hitTimer = 0xC;
                    Effect_Spawn_80069918(0x109, &o->tip);
                    Camera_Shake_80048A20(0);
                    Sound_PlaySE_800878D0(0x60);
                    SpecterLand_Boss2_RumbleStrong_8013D9DC();
                } else {
                    func_800A3820(&s28, 0, 8);
                    s28.vx = o->tip.vx;
                    s28.vy = o->tip.vy;
                    s28.vz = o->tip.vz;
                    s20 = s28;
                    SpecterLand_Boss2_SetAnim_801406F8(i + 0xB);
                    D_80144BE8_bossCtl.hitTimer = 0x1E;
                    D_80144BE8_bossCtl.state = 0xC;
                    Effect_Spawn_80069918(0x105, &s20);
                    Effect_SpawnGlow_8006EDD8(&s20, 0, 0x300, 0);
                    SpecterLand_Boss2_SpawnShardBurst_8013D4A4(&s20);
                    Camera_Shake_80048A20(1);
                    func_800A3820(&s30, 0, 8);
                    s30.vx = D_800EC2A0_player.posX - s20.vx;
                    s30.vy = D_800EC2A0_player.posY - s20.vy;
                    s30.vz = D_800EC2A0_player.posZ - s20.vz;
                    s28 = s30;
                    Effect_SpawnRings_800702E4(&s20, D_80144014_blastRing, 1, 0, &s28);
                    Sound_PlaySE_800878D0(0x4D);
                    Sound_PlaySE_800878D0(0x82);
                    SpecterLand_Boss2_SetPaletteFlash_80140630(0x32);
                    SpecterLand_Boss2_RumbleStrong_8013D9DC();
                    if (--o->hp == 0) {
                        Collision_Remove_80072078(&q->posX);
                        SpecterLand_Boss2_DetachPart_8013F78C(o, i * -0x28 + 0x14, -0x50, -8);
                        Sound_PlaySE_800878D0(0x79);
                    }
                }
            }
        }
    }
    if (D_80144BE8_bossCtl.hitTimer != 0) {
        D_80144BE8_bossCtl.hitTimer--;
    }
    if (D_80144BE8_bossCtl.flashTimer != 0) {
        D_80144BE8_bossCtl.flashTimer--;
    }
    D_80144BE8_bossCtl.frameCount++;
    SpecterLand_Boss2_UpdateDrones_8013FAA4();
    SpecterLand_Boss2_UpdateBeams_8013E8D4();
    SpecterLand_Boss2_UpdateMortars_8013F198();
    SpecterLand_Boss2_UpdateShards_8013D60C();
    SpecterLand_Boss2_UpdateChargeSparks_8013E22C();
    SpecterLand_Boss2_DrawZaps_8013E564();
    SpecterLand_Boss2_UpdatePaletteCycle_8014063C();
    SpecterLand_Boss2_KnockbackPlayer_8013F598(D_80144460_bossParts);
}
