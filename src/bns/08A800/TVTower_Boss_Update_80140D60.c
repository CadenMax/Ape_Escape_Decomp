#include "ctx.h"
#include "player.h"

typedef struct {
    u16 min;
    u16 max;
} Range;

typedef struct Obj {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x50 - 0x30];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    u16 frame;
    u8 pad5E[2];
    SVECTOR unk60;
    u8 pad68[0x70 - 0x68];
    u8 unk70;
    u8 state;
    u8 unk72;
    u8 unk73;
    Range *anim;
    u16 animIdx;
    u8 pad7A;
    u8 unk7B;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    SVECTOR unk88;
    SVECTOR unk90;
    SVECTOR unk98;
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    u8 padAC;
    u8 unkAD;
    u8 unkAE;
    u8 unkAF;
    u16 unkB0;
    u16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    u8 unkBA;
    u8 unkBB;
    s32 unkBC;
    s32 unkC0;
} Obj;

typedef struct {
    u8 pad[6];
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
} Ctl;

typedef struct {
    u8 pad[0x24];
    s16 unk24;
} Hit;

extern Obj D_80143D70_bossActors;
extern Ctl D_80143EF8_bossCtl;
extern u8 D_80143F04_waitingFlag;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7E_zako0Status;
extern SVECTOR D_80143AC4_divePoints[];
extern u8 D_80143850_hitRing[];
extern u8 D_80143754_impactRing[];
extern u8 D_801437A8_explodeRings[];
extern u8 D_8014394C_chargeRings[];
extern u8 D_801438F8_groundWaveRing[];
extern u8 D_80143718_fxScripts[];

extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern Hit *Collision_GetShape_800721D0(s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void TVTower_SpawnDebris_8013D554(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void *func_800A3820(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void TVTower_VibrateHit_8013DA8C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void TVTower_SpawnSmoke8_8013DE24(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void TVTower_LoopSEBStop_8013DC38(s32);
extern void TVTower_Boss_StartTakeoff_8014097C(Obj *);
extern void TVTower_Boss_ClearBomb_8013F190(void);
extern void Player_SetMode_8007B3D4(s32);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void TVTower_Boss_StepToTarget_801407FC(Obj *, s32, s32, s32);
extern s32 TVTower_Boss_NearTarget_80140794(Obj *, s32);
extern void TVTower_ScreenTint_8013E464(u32);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void TVTower_LoopSEAStart_8013DBA8(s32);
extern void Collision_Remove_80072078(void *);
extern void TVTower_LoopSEAStop_8013DBD0(s32);
extern void TVTower_VibrateWeak_8013DAB4(void);
extern void TVTower_VibrateStrong_8013DADC(void);
extern void TVTower_SetActorAnim_80140948(Obj *, s32);
extern void TVTower_Boss_PushBack_80140BF0(Obj *, s32, s32);
extern void TVTower_Boss_FireFX_80140A90(Obj *);
extern void TVTower_Boss_StartChargeFX_8013E53C(SVECTOR *, s32);
extern void TVTower_Boss_LaunchDrones_8013F6EC(SVECTOR *);
extern void TVTower_Boss_StartGroundWaves_8013ED18(SVECTOR *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void TVTower_Boss_StartRetreat_80140A18(Obj *);
extern u32 func_800303E0(s32);
extern void TVTower_Boss_DropBomb_8013F1B4(SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void TVTower_Boss_Draw_8013EBC8(void);
extern void TVTower_Boss_LaunchMissile_8013DE7C(SVECTOR *);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void TVTower_Boss_UpdateMissiles_8013DF68(Obj *);
extern void TVTower_UpdateDebris_8013D6BC(void);
extern void TVTower_Boss_UpdateChargeFX_8013E6E4(void);
extern void TVTower_Boss_UpdateDrones_8013F8B8(void);
extern void TVTower_Boss_UpdateBomb_8013F240(void);
extern void TVTower_Boss_UpdateGroundWaves_8013EE1C(Obj *);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Room 0x44 stage actor: a flying boss with 6 hp. It takes off, orbits, launches missiles, drones or ground waves, dives at Spike, slams and drops a bomb, then retreats and lands. Its death sets D_800E6A7E_zako0Status = 1, which the room gimmick turns into the ending cutscene and a stage clear.
void TVTower_Boss_Update_80140D60(void) {
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    SVECTOR v30;
    SVECTOR v38;
    SVECTOR v40;
    SVECTOR v48;
    SVECTOR v50;
    SVECTOR v58;
    SVECTOR v60;
    SVECTOR v68;
    Obj *o;
    SVECTOR *sc;
    Hit *h;
    Ctl *e;
    Player *pl;
    SVECTOR *tp;
    MATRIX *m;
    u16 f;
    s32 i;
    s32 best;
    u32 bestd;
    u32 d;
    s32 t;
    s32 a;
    s32 kk;
    s32 tb;
    s32 tc;
    s32 u;

    sc = (SVECTOR *)0x1F800000;
    o = &D_80143D70_bossActors;
    if (o->unkAD == 1) {
        return;
    }
    f = o->frame;
    o->frame = f + 1;
    if (o->anim[o->animIdx].max < o->frame) {
        o->frame = f;
        o->unkBB = 0;
    }
    sc[0].vy = 0;
    sc[0].vx = D_800EC2A0_player.posX - o->x;
    sc[0].vz = D_800EC2A0_player.posZ - o->z;
    func_80030200((SVECTOR *)0x1F800000, (SVECTOR *)0x1F800000);
    sc[1].vy = 0;
    sc[1].vx = o->unk88.vx - o->x;
    sc[1].vz = o->unk88.vz - o->z;
    func_80030200((SVECTOR *)0x1F800008, (SVECTOR *)0x1F800008);
    sc[2].vx = 0;
    sc[2].vz = 0;
    sc[2].vy = o->unk88.vy - o->y;
    func_80030200((SVECTOR *)0x1F800010, (SVECTOR *)0x1F800010);
    if (o->unkAF != 0 && (o->unk50 >> 28) == 0xB && o->state < 0x14 && o->unkAE == 0) {
        h = Collision_GetShape_800721D0(*(u16 *)&o->unk50 & 0xFFF);
        v18.vx = o->x + o->unk60.vx / 4;
        v18.vy = 0;
        v18.vz = o->z + o->unk60.vz / 4;
        if ((o->animIdx == 1 || o->animIdx == 8 || o->animIdx == 3 || o->animIdx == 6)
            && (h->unk24 & 0xFF00) != 0xD00 && (h->unk24 & 0xFF00) != 0xF00) {
            if (o->y >= -0x11FF) {
                v18.vy = o->y - 0x200;
            } else {
                v18.vy = o->y;
            }
            Effect_Explosion_8006B450(v18.vx, v18.vy, v18.vz);
            TVTower_SpawnDebris_8013D554(&v18);
            Camera_Shake_80048A20(1);
            func_800A3820(&v28, 0, 8);
            v28.vx = D_800EC2A0_player.dir.vx;
            v28.vz = D_800EC2A0_player.dir.vz;
            v20 = v28;
            Effect_SpawnRings_800702E4(&v18, D_80143850_hitRing, 1, 0, &v20);
            v18.vy = 0;
            v18.vx = D_800EC2A0_player.posX - o->x;
            v18.vz = D_800EC2A0_player.posZ - o->z;
            func_80030200(&v18, &v18);
            o->unkB4 = -v18.vx / 16;
            o->unkB6 = 0;
            o->unkB8 = -v18.vz / 16;
            o->state = 0x14;
            o->unkAE = 0x18;
            o->unkB2 = 0x18;
            o->unk7B = 0;
            o->unkAF--;
            TVTower_VibrateHit_8013DA8C();
            Sound_PlaySE_800878D0(0x95);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x78);
        } else {
            o->unkAE = 0xC;
            v18.vy = o->y - 0x100;
            TVTower_SpawnSmoke8_8013DE24(&v18);
            TVTower_SpawnSmoke8_8013DE24(&v18);
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x22);
            Sound_PlaySE_800878D0(0x60);
            TVTower_VibrateHit_8013DA8C();
        }
    }
    switch (o->state) {
    case 20:
        o->x += o->unkB4;
        o->y -= 8;
        o->z += o->unkB8;
        o->unkB4 = o->unkB4 * 3 / 4;
        o->unkB8 = o->unkB8 * 3 / 4;
        o->unkB0 = 0x7530;
        o->unkA4 = (o->unkA4 + 0x1022) % 0x1000;
        o->unkA0 = (o->unkA0 + 0xFF5) % 0x1000;
        func_800A3820(&v20, 0, 8);
        v20.vx = o->x + o->unk60.vx / 4;
        v20.vy = o->y - 0x80;
        v20.vz = o->z + o->unk60.vz / 4;
        v18 = v20;
        Effect_Spawn_80069918(7, &v18);
        Effect_Spawn_80069918(5, &v18);
        if (--o->unkB2 == 0) {
            TVTower_LoopSEBStop_8013DC38(0xBB);
            TVTower_Boss_StartTakeoff_8014097C(o);
            Sound_PlaySE_800878D0(0xBA);
            if (o->unkAF == 0) {
                o->state = 0x15;
                o->unk88.vy = -0x1680;
                o->unk88.vx = 0;
                o->unk88.vz = 0x400;
                o->unk90 = o->unk88;
                TVTower_Boss_ClearBomb_8013F190();
                Player_SetMode_8007B3D4(0xE);
            }
        }
        break;
    case 21:
        Camera_EndSlingshotAim_8004B530();
        TVTower_Boss_StepToTarget_801407FC(o, 0x18, 0x18, 0x18);
        { s32 k = ((RND() >> 8) & 7) + 0x1000; o->unkA0 = (o->unkA0 + k - 3) % 0x1000; }
        { s32 k = ((RND() >> 8) & 7) + 0x1000; o->unkA4 = (o->unkA4 + k - 3) % 0x1000; }
        if (TVTower_Boss_NearTarget_80140794(o, 0x40)) {
            o->state = 0x16;
            o->unk90.vy = -0x1000;
            o->unkB6 = -0xA;
            o->unkB2 = 2;
            o->unkC0 = 0x38;
        }
        if (((RND() >> 8) & 7) == 0) {
            o->unkB0 = 4;
        }
        if (((RND() >> 8) & 0xF) == 0) {
            Sound_PlaySE_800878D0(0x4B);
        }
        if (((RND() >> 8) & 7) == 0) {
            Sound_PlaySE_800878D0(0x4D);
        }
        break;
    case 22:
        Camera_EndSlingshotAim_8004B530();
        { s32 k = o->unkC0 + 0x1000; o->unkA0 = (o->unkA0 + k) % 0x1000; }
        { s32 k = o->unkC0 + 0x1000; o->unkA4 = (o->unkA4 + k) % 0x1000; }
        o->y += o->unkB6;
        o->unkB6 += 0x28;
        if (o->y >= -0xFFF) {
            o->y = -0x1000;
            o->unkC0 = -o->unkC0;
            o->unkB6 = -o->unkB6 / 3;
            if (--o->unkB2 == 0) {
                o->state = 0x17;
                o->unkB2 = 0xB4;
                Sound_PlaySE_800878D0(0x78);
            } else {
                func_800A3820(&v28, 0, 8);
                v28.vy = -0x1010;
                v28.vx = o->x;
                v28.vz = o->z;
                v20 = v28;
                Effect_SpawnRings_800702E4(&v20, D_80143754_impactRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x4D);
            }
            Camera_Shake_80048A20(1);
        }
        break;
    case 23:
        Camera_EndSlingshotAim_8004B530();
        if (--o->unkB2 == 0) {
            o->unkAD = 1;
            break;
        }
        if ((u16)(o->unkB2 - 0xAF) < 4) {
            TVTower_ScreenTint_8013E464(0xE6F0FF);
            o->unkC0 = 0xA0;
            o->unkBA = 1;
            Sound_PlaySE_800878D0(0xBD);
            Sound_PlaySE_800878D0(0x79);
        }
        if (o->unkB2 < 0xAE && o->unkC0 != 0) {
            { u8 a8 = o->unkC0; TVTower_ScreenTint_8013E464(((a8 >> 2) << 16) | ((a8 >> 1) << 8) | a8); }
            o->unkC0--;
        }
        if (o->unkB2 == 0xAF) {
            func_800A3820(&v30, 0, 8);
            v30.vy = -0xF00;
            v30.vx = o->x;
            v30.vz = o->z;
            v28 = v30;
            TVTower_SpawnDebris_8013D554(&v28);
            Effect_SpawnGlow_8006EDD8(&v28, 0, 0xBB8, 5);
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings, 3, 0, 0);
            v28.vy = -0x1040;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 6, 0);
            v28.vy = -0x129E;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 0xD, 0);
            v28.vy = -0x13E8;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 0x16, 0);
            { s32 k; for (k = 0x14; k >= 0; k--) {
                v28.vx = o->x + (((u16)RND() >> 8) - 0x80) * 4;
                { s32 dy = (RND() >> 6) & 0x3FC; v28.vy = -0x1000 - dy; }
                v28.vz = o->z + (((u16)RND() >> 8) - 0x80) * 4;
                Effect_Spawn_80069918(6, &v28);
            } }
            TVTower_LoopSEAStart_8013DBA8(0xBC);
            Sound_PlaySE_800878D0(0x79);
            Collision_Remove_80072078(&o->x);
        }
        if (o->unkB2 == 0x8C) {
            TVTower_LoopSEAStop_8013DBD0(0xBC);
        }
        if (o->unkB2 >= 0x69) {
            if ((o->unkB2 & 7) == 0) {
                Sound_PlaySE_800878D0(0x79);
            }
            if ((o->unkB2 & 0xF) == 0) {
                Sound_PlaySE_800878D0(0x80);
            }
        }
        if (o->unkB2 < 0x50) {
            Camera_Shake_80048A20(0);
        } else if (o->unkB2 < 0x78) {
            Camera_Shake_80048A20(1);
            TVTower_VibrateWeak_8013DAB4();
        } else {
            Camera_Shake_80048A20(2);
            TVTower_VibrateStrong_8013DADC();
        }
        if (o->unkB2 > 0x50) {
            func_800A3820(&v38, 0, 8);
            v38.vx = o->x + (((u16)RND() >> 8) - 0x80) * 8;
            v38.vy = -0x1000 - ((u16)RND() >> 8) * 3;
            v38.vz = o->z + (((u16)RND() >> 8) - 0x80) * 8;
            v30 = v38;
            Effect_Spawn_80069918(7, &v30);
        }
        if (o->unkB2 > 0x78) {
            func_800A3820(&v40, 0, 8);
            v40.vx = o->x + (((u16)RND() >> 8) - 0x80) * 4;
            { s32 dy = (RND() >> 7) & 0x1FE; v40.vy = -0x1000 - dy; }
            v40.vz = o->z + (((u16)RND() >> 8) - 0x80) * 4;
            v38 = v40;
            Effect_Spawn_80069918(7, &v38);
        }
        if (o->unkB2 == 0x96) {
            { s32 k; for (k = 0x14; k >= 0; k--) {
                v40.vx = o->x;
                { s32 dy = (RND() >> 6) & 0x3FC; v40.vy = -0x1000 - dy; }
                v40.vz = o->z;
                Effect_Spawn_80069918(5, &v40);
            } }
        }
        if (o->unkB2 == 0x1E) {
            D_800E6A7E_zako0Status = 1;
        }
        break;
    case 0:
        o->x = 0;
        kk = -0x1000;
        o->y = kk;
        o->z = 0x1400;
        o->unk88.vz = 0x400;
        o->unk88.vx = 0;
        o->unk88.vy = kk;
        o->unk90 = o->unk88;
        o->unkA8 = 0x22;
        if (D_80143EF8_bossCtl.unkC != 0) {
            break;
        }
        if (o->unkBB == 0 && o->animIdx != 2) {
            TVTower_SetActorAnim_80140948(o, 2);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x60);
            Camera_Shake_80048A20(1);
        }
        if (--o->unkB2 == 0) {
            o->state = 2;
            D_80143EF8_bossCtl.unk8 = 0x14;
            D_80143EF8_bossCtl.unk7 = 2;
        }
        TVTower_Boss_PushBack_80140BF0(o, 3, 1);
        break;
    case 2:
        {
            Ctl *e1 = &D_80143EF8_bossCtl;
            if (e1->unk7 == 0 && e1->unk8 == 0) {
                o->state = 3;
                o->unkB2 = o->unkAF * 30 + 0x48;
                TVTower_SetActorAnim_80140948(o, 6);
                TVTower_Boss_FireFX_80140A90(o);
                e1->unk8 = 0x3F;
                TVTower_LoopSEAStop_8013DBD0(0xBE);
            }
            if (e1->unk8 != 0) {
                D_80143EF8_bossCtl.unk8--;
            }
        }
        {
            Ctl *e2 = &D_80143EF8_bossCtl;
            if (e2->unk7 != 0 && e2->unk8 == 0) {
                e2->unk7--;
                e2->unkA = 0x1E;
                v48.vx = o->x + o->unk60.vx / 3;
                v48.vy = o->y - 0x380;
                { u16 r = D_800AE9D0_rand1 * 5 + 1; e2->unk6 = (r >> 8) & 1; D_800AE9D0_rand1 = r; }
                e2->unk8 = 0x12C;
                e2->unkD = 0;
                v48.vz = o->z + o->unk60.vz / 3;
                TVTower_Boss_StartChargeFX_8013E53C(&v48, *(volatile u8 *)&e2->unk6);
                Sound_PlaySE_800878D0(0x8E);
                Sound_PlaySE_800878D0(0x80);
                Effect_SpawnRings_800702E4(&v48, D_8014394C_chargeRings + e2->unk6 * 0x54, 3, 6, &o->unk60);
            }
        }
        {
            Ctl *e3 = &D_80143EF8_bossCtl;
            if (e3->unkA != 0) {
                e3->unkA--;
                e3->unk8++;
                if (e3->unkA == 0) {
                    v50.vx = o->x + o->unk60.vx / 3;
                    v50.vy = o->y - 0x380;
                    v50.vz = o->z + o->unk60.vz / 3;
                    if (e3->unk6 == 0) {
                        e3->unk8 = 0x12C;
                        TVTower_Boss_LaunchDrones_8013F6EC(&v50);
                    } else {
                        e3->unk8 = 0x78;
                        TVTower_Boss_StartGroundWaves_8013ED18(&v50);
                        Effect_SpawnRings_800702E4(&v50, D_801438F8_groundWaveRing, 2, 3, &o->unk60);
                        Effect_Spawn_80069918(0x113, &v50);
                    }
                }
            }
        }
        TVTower_Boss_PushBack_80140BF0(o, 3, 1);
        break;
    case 3:
        if (--o->unkB2 == 0) {
            o->state = 4;
            TVTower_SetActorAnim_80140948(o, 7);
            Sound_PlaySE_800878D0(0x27);
            Sound_PlaySE_800878D0(0x28);
        }
        e = &D_80143EF8_bossCtl;
        if (e->unk8 != 0) {
            e->unk8--;
            TVTower_Boss_PushBack_80140BF0(o, e->unk8 >> 4, 1);
        }
        break;
    case 4:
        if (o->unkBB == 0) {
            TVTower_Boss_StartTakeoff_8014097C(o);
        }
        break;
    case 8:
        Camera_Shake_80048A20(0);
        if (o->unkB2 != 0 && --o->unkB2 == 0) {
            o->unkB0 = 0x7530;
            o->unkBC = 0;
            TVTower_LoopSEAStart_8013DBA8(0xBE);
            Sound_PlaySE_800878D0(0x4D);
        }
        if (o->unkBB != 0) {
            break;
        }
        o->unk90.vy = o->unk88.vy;
        if ((u32)o->unkBC < 0x2A) {
            TVTower_Boss_StepToTarget_801407FC(o, 5, 5, 5);
            o->y += o->unkB6;
            if (++o->unkB6 < 0) {
                o->unkB6 = 0;
            }
        } else {
            TVTower_Boss_StepToTarget_801407FC(o, 0x30, 0x40, 0x30);
        }
        if (o->unkBC == 0x2F) {
            func_800A3820(&v58, 0, 8);
            v58.vx = o->x;
            v58.vy = o->y + 0x100;
            v58.vz = o->z;
            v50 = v58;
            Effect_SpawnRings_800702E4(&v50, D_80143754_impactRing, 1, 0, 0);
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
        }
        if (TVTower_Boss_NearTarget_80140794(o, 0x40)) {
            o->state = 9;
            o->unkA8 = 0x38;
            o->unk80 = 0x16;
            if ((RND() >> 8) & 1) {
                o->unk80 = -0x16;
            }
            o->unk73 = 1;
            o->unkB0 = 0;
            o->unkBC = 0;
            o->unk90.vx = o->x - o->unk80;
            o->unk90.vz = o->z;
            o->unkB2 = ((u16)RND() >> 9) + 0x12C;
            TVTower_LoopSEAStop_8013DBD0(0xBE);
            Sound_PlaySE_800878D0(0xBA);
        }
        break;
    case 9:
        TVTower_SetActorAnim_80140948(o, 0);
        if (o->unk73 != 0) {
            break;
        }
        if (o->unk7C == 0x400) {
            o->unkB0 = 8;
        }
        if (o->unk80 > 0) {
            o->unk60.vx = -func_8002FB70(o->unk7C);
            o->unk60.vz = func_8002FC40(o->unk7C);
        } else {
            o->unk60.vx = func_8002FB70(o->unk7C);
            o->unk60.vz = -func_8002FC40(o->unk7C);
        }
        o->unk60.vy = 0;
        o->x = (func_8002FC40(o->unk7C) * o->unk84) >> 12;
        o->z = ((func_8002FB70(o->unk7C) * o->unk84) >> 12) + 0x400;
        o->y = -0x1480;
        o->unk7C = (o->unk7C + o->unk80 + 0x1000) % 0x1000;
        o->unk84 = (u32)(o->unk84 * 31 + 0x578) >> 5;
        if (--o->unkB2 == 0) {
            TVTower_Boss_StartRetreat_80140A18(o);
            break;
        }
        if ((u32)o->unkBC < 0x47 || o->unkB2 < 0x47 || o->unkB2 % 63 != 0) {
            break;
        }
        if (o->unkAF >= 5 || (o->unkAF >= 3 && ((RND() >> 8) & 7) >= 5)) {
            o->unk7B = 3;
            Sound_PlaySE_800878D0(0xA8);
            Sound_PlaySE_800878D0(0x80);
        } else {
            best = 2;
            bestd = 0x4000;
            for (i = 4; i >= 0; i--) {
                tp = &D_80143AC4_divePoints[i];
                d = func_800303E0((o->x - tp->vx) * (o->x - tp->vx) + (o->z - tp->vz) * (o->z - tp->vz));
                if (d < bestd) {
                    bestd = d;
                    best = i;
                }
            }
            o->state = 0xA;
            o->unk73 = 1;
            o->unkB2 = 0xA;
            o->unkB6 = 0x32;
            o->unk72 = best;
            o->unkA8 = 0x22;
            o->unk88.vx = D_80143AC4_divePoints[o->unk72].vx;
            o->unk88.vy = D_80143AC4_divePoints[o->unk72].vy;
            o->unk88.vz = D_80143AC4_divePoints[o->unk72].vz;
            o->unk90 = o->unk88;
            Sound_PlaySE_800878D0(0xBA);
            Sound_PlaySE_800878D0(0xAC);
        }
        break;
    case 10:
        if (o->unk73 != 0) {
            o->y += 6;
            break;
        }
        o->unkA8 = 0x44;
        if (o->unkB0 == 0) {
            o->unkB0 = 0x7530;
            TVTower_LoopSEAStart_8013DBA8(0xBC);
        }
        if (o->unkB2 != 0) {
            o->y += o->unkB6;
            o->unkB6 -= 0xA;
            if (--o->unkB2 != 0) {
                break;
            }
            func_800A3820(&v60, 0, 8);
            v60.vx = o->x;
            v60.vy = o->y;
            v60.vz = o->z;
            v58 = v60;
            Effect_SpawnRings_800702E4(&v58, D_80143754_impactRing, 1, 0, 0);
            Effect_Explosion_8006B450(v58.vx, v58.vy, v58.vz);
            Camera_Shake_80048A20(2);
            o->unkB6 = -0xF0;
            TVTower_LoopSEAStop_8013DBD0(0xBC);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
            break;
        }
        TVTower_Boss_StepToTarget_801407FC(o, 0x40, 0x20, 0x40);
        o->y += o->unkB6;
        o->unkB6 += 0x14;
        if (o->unkB6 > 0) {
            o->unkB6 = 0;
        }
        if (TVTower_Boss_NearTarget_80140794(o, 0x5F4)) {
            o->unk90.vx = D_800EC2A0_player.posX;
            o->unk90.vy = D_800EC2A0_player.posY;
            o->unk90.vz = D_800EC2A0_player.posZ;
        }
        if (TVTower_Boss_NearTarget_80140794(o, 0x60)) {
            o->state = 0xB;
            o->unk73 = 1;
            o->unkB0 = 8;
            o->unk88.vx = D_800EC2A0_player.posX;
            o->unk88.vy = D_800EC2A0_player.posY;
            o->unk88.vz = D_800EC2A0_player.posZ;
        }
        break;
    case 11:
        o->y -= 0xE;
        if (o->unk73 == 0) {
            o->state = 0xC;
            o->unkB2 = 0x4E;
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 12:
        pl = &D_800EC2A0_player;
        o->unkA8 = 4;
        o->unk88.vx = pl->posX;
        o->unk88.vy = pl->posY - 0x100;
        o->unk88.vz = pl->posZ;
        o->unk90 = o->unk88;
        o->y += 8;
        if (--o->unkB2 == 0x2E) {
            TVTower_SetActorAnim_80140948(o, 8);
            TVTower_Boss_FireFX_80140A90(o);
        }
        if (o->unkB2 == 0) {
            TVTower_SetActorAnim_80140948(o, 1);
            o->state = 0xD;
            o->unkB6 = -0x32;
            o->unkA8 = 0xB;
            o->unk88.vy = -0x1258;
            o->unk88.vx = pl->posX;
            o->unk88.vz = pl->posZ;
            o->unk90 = o->unk88;
            Sound_PlaySE_800878D0(0x8C);
        }
        break;
    case 13:
        TVTower_Boss_StepToTarget_801407FC(o, 0x50, 0, 0x50);
        o->unkA8 = 0xB;
        o->y += o->unkB6;
        o->unkB6 += 4;
        if (o->y >= -0x1257) {
            o->unkB6 = 0x14;
            o->state = 0xE;
            o->y = -0x1258;
            o->unkB0 = 0x7530;
            o->unk88.vy = -0x1258;
            o->unk88.vx = o->x + sc[1].vx;
            o->unk88.vz = o->z + sc[1].vz;
            func_800A3820(&v60, 0, 8);
            v60.vx = o->x;
            v60.vy = o->y;
            v60.vz = o->z;
            v58 = v60;
            TVTower_Boss_DropBomb_8013F1B4(&v58);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0xBA);
        }
        Camera_Shake_80048A20(1);
        break;
    case 14:
        TVTower_Boss_StepToTarget_801407FC(o, 0x50, 0, 0x50);
        o->y += o->unkB6;
        o->unkB6 -= 4;
        if (o->unkB6 < 0) {
            o->unk88.vy = -0x1680;
        }
        o->unk90 = o->unk88;
        if (o->y >= -0x1257) {
            o->y = -0x1258;
        }
        if (o->y < -0x1680) {
            o->y = -0x1680;
        }
        if (TVTower_Boss_NearTarget_80140794(o, 0x80)) {
            TVTower_Boss_StartRetreat_80140A18(o);
        }
        break;
    case 15:
        TVTower_Boss_StepToTarget_801407FC(o, 0x40, 0x40, 0x40);
        if (o->unkBB == 0) {
            TVTower_SetActorAnim_80140948(o, 0);
        }
        if (TVTower_Boss_NearTarget_80140794(o, 0x60)) {
            o->z = 0x1400;
            o->state = 0x10;
            o->unk88.vy = -0x1240;
            o->unk88.vz = 0x400;
            o->x = 0;
            o->unk88.vx = 0;
            o->unk90 = o->unk88;
            o->unkA8 = 0x22;
            o->unk73 = 1;
            o->unkB6 = -0x1E;
            o->unkB0 = 6;
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 16:
        if (o->unk73 != 0) {
            o->y += o->unkB6;
            o->unkB6 += 2;
            if (o->unkB6 >= 0x37) {
                o->unkB6 = 0x36;
            }
        } else {
            if (o->unkB0 == 0) {
                o->unkB0 = 0x7530;
                TVTower_LoopSEAStart_8013DBA8(0xBC);
            }
            o->unkB6 -= 6;
            if (o->unkB6 < 0x10) {
                o->unkB6 = 0x10;
            }
            o->y += o->unkB6;
            {
                s32 ty = -0x1000 - o->y;
                if (ty >= 0x200) {
                    ty = 0x1FF;
                }
                TVTower_Boss_PushBack_80140BF0(o, ty >> 7, 0);
            }
        }
        if (o->y >= -0xFFF) {
            o->y = -0x1000;
            Camera_Shake_80048A20(1);
            func_800A3820(&v60, 0, 8);
            v60.vy = -0x1020;
            v60.vx = o->x;
            v60.vz = o->z;
            v58 = v60;
            Effect_SpawnRings_800702E4(&v58, D_80143754_impactRing, 2, 0, 0);
            o->unkB2 = 0x50;
            o->state = 0;
            TVTower_SetActorAnim_80140948(o, 4);
            TVTower_LoopSEBStop_8013DC38(0xBB);
            TVTower_LoopSEAStop_8013DBD0(0xBC);
            TVTower_LoopSEAStart_8013DBA8(0xBE);
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x79);
        }
        break;
    }
    if ((*(u32 *)&o->unk70 & 0xFF00FF00) != 0x900) {
        func_800A3820(&v60, 0, 8);
        v60.vx = o->unk90.vx - o->x;
        v60.vz = o->unk90.vz - o->z;
        o->unk60.vy = 0;
        v58 = v60;
        func_80030200(&v58, &v58);
        t = (o->unk60.vx * v58.vx + o->unk60.vz * v58.vz) >> 12;
        if (func_8002FC40(o->unkA8 * 2) < t) {
            o->unk73 = 0;
        }
        if (t < func_8002FC40(o->unkA8)) {
            m = (MATRIX *)(sc + 3);
            tc = (o->unk60.vz * v58.vx - o->unk60.vx * v58.vz) >> 12;
            a = o->unkA8;
            Matrix_Identity_8004639C(m);
            if (tc < 0) {
                a = -a;
            }
            func_800308B0(a, m);
            func_800300D0(m, &o->unk60, &o->unk60);
            func_80030200(&o->unk60, &o->unk60);
        }
    }
    if (o->state != 0x14) {
        if (o->unk90.vy < o->y) {
            o->unkA0 = (o->unkA0 + 0xFF5) % 0x1000;
            if ((u32)(o->unkA0 - 0x801) < 0x6A9) {
                o->unkA0 = 0xEAA;
            }
        } else if (o->y < o->unk90.vy) {
            o->unkA0 = (o->unkA0 + 0x100B) % 0x1000;
            if ((u32)(o->unkA0 - 0x156) < 0x6AA) {
                o->unkA0 = 0x155;
            }
        } else if (o->unkA0 != 0) {
            if (o->unkA0 > 0x800) {
                o->unkA0 = (o->unkA0 + 0x100B) % 0x1000;
            } else {
                o->unkA0 = (o->unkA0 + 0xFF5) % 0x1000;
            }
            if ((u32)(o->unkA0 - 0x16) >= 0xFD4) {
                o->unkA0 = 0;
            }
        }
    }
    o->unk60.vy = func_8002FB70(o->unkA0);
    u = o->unk60.vz * o->unk98.vx;
    u = (u - o->unk60.vx * o->unk98.vz) >> 12;
    do {
    if (o->unk60.vx != o->unk98.vx || o->unk60.vz != o->unk98.vz) {
        { s32 k = u < 0 ? -0xB : 0xB; s32 w; k += 0x1000; w = o->unkA4; w += k; o->unkA4 = w % 0x1000; }
        if (o->unkA4 < 0x800) {
            if (o->unkA4 >= 0xE4) {
                o->unkA4 = 0xE3;
            }
        } else if (o->unkA4 < 0xF1C) {
            o->unkA4 = 0xF1C;
        }
    } else if (o->unkA4 != 0) {
        if (o->unkA4 < 0x800) {
            o->unkA4 = (o->unkA4 + 0xFF5) % 0x1000;
            if (o->unkA4 > 0x800) {
                o->unkA4 = 0;
            }
        } else {
            o->unkA4 = (o->unkA4 + 0x100B) % 0x1000;
            if (o->unkA4 < 0x800) {
                o->unkA4 = 0;
            }
        }
    }
    } while (0);
    TVTower_Boss_Draw_8013EBC8();
    o->unkBC++;
    if (o->unkAE != 0) {
        o->unkAE--;
    }
    if (D_80143F04_waitingFlag == 0) {
        if (o->unk7B != 0 && (o->unkBC & 3) == 0) {
            func_800A3820(&v68, 0, 8);
            v68.vx = o->x;
            v68.vy = o->y - 0x100;
            v68.vz = o->z;
            v60 = v68;
            TVTower_Boss_LaunchMissile_8013DE7C(&v60);
            o->unk7B--;
        }
        if (o->state != 0x17 && (o->unkAF < 5 || o->state == 0x14)) {
            func_800A3820(&v68, 0, 8);
            v68.vx = o->x + (((u16)RND() >> 8) - 0x80) * 8;
            v68.vy = o->y - (((RND() >> 6) & 0x3FC) + 0x100);
            v68.vz = o->z + (((u16)RND() >> 8) - 0x80) * 8;
            v60 = v68;
            Effect_Spawn_80069918(7, &v60);
            if (o->state >= 0x15) {
                Effect_Spawn_80069918(((RND() >> 8) & 3) ? 0x27 : 0x102, &v60);
            }
            Effect_SpawnSmoke_8006D5A8(&v60);
        }
        if (o->unkB0 != 0) {
            o->unkB0--;
            v68.vx = o->x + o->unk60.vz / 4;
            v68.vy = o->y - 0x1A4;
            v68.vz = o->z - o->unk60.vx / 4;
            Effect_SpawnFrom_8006974C(0xC8, &v68, D_80143718_fxScripts, 0);
            v68.vx = o->x - o->unk60.vz / 4;
            v68.vz = o->z + o->unk60.vx / 4;
            Effect_SpawnFrom_8006974C(0xC8, &v68, D_80143718_fxScripts, 0);
        }
    }
    o->unk98 = o->unk60;
    TVTower_Boss_UpdateMissiles_8013DF68(o);
    TVTower_UpdateDebris_8013D6BC();
    TVTower_Boss_UpdateChargeFX_8013E6E4();
    TVTower_Boss_UpdateDrones_8013F8B8();
    TVTower_Boss_UpdateBomb_8013F240();
    TVTower_Boss_UpdateGroundWaves_8013EE1C(o);
}
