#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Obj {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x14];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u8 pad4C[4];
    /* 0x50 */ u32 unk50;
    /* 0x54 */ u8 pad54[0xC];
    /* 0x60 */ SVECTOR unk60;
    /* 0x68 */ u8 pad68[0x10];
    /* 0x78 */ u16 unk78;
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 pad7D;
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 pad7F;
    /* 0x80 */ s16 unk80;
    /* 0x82 */ s16 unk82;
    /* 0x84 */ s16 unk84;
    /* 0x86 */ s16 unk86;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ s16 unk8A;
    /* 0x8C */ u8 unk8C;
    /* 0x8D */ u8 pad8D;
    /* 0x8E */ s16 unk8E;
    /* 0x90 */ u16 unk90;
    /* 0x92 */ s16 unk92;
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
} Obj;

typedef struct State {
    u8 unk0;
    u8 state;
    u8 unk2;
    u8 unk3;
    s32 unk4;
    u8 unk8;
} State;

extern Obj D_80142338_boss;
extern State D_80142320_bossCtl;
extern u8 D_80142321_bossState;
extern u8 D_80142322_orbLaunchSE;
extern u8 D_80142323;
extern SVECTOR D_80142318_bossCenterP2;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141F88_fxScripts[];

extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_800303E0(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void FinalGet_SetBossState_8013F398(s8);
extern void FinalGet_SetBossAnim_8013F3A4(Obj *, s32);
extern void FinalGet_StepBossAnim_8013F3DC(Obj *);
extern void FinalGet_BossDrawScaled_8013DDC4(Obj *);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void FinalGet_ShieldRestore_80140F68(Obj *, SVECTOR *);
extern void FinalGet_ShieldBreak_80140F08(Obj *, SVECTOR *);
extern void func_8006E614(SVECTOR *, s32, s32, s32);
extern void Effect_SpawnZigzag_80070BD0(SVECTOR *, s32, s32, s32);
extern s32 FinalGet_OrbSpawn_80140020(void);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Collision_GetShape_800721D0(s32);
extern void Collision_GetType_80072214(s32);
extern void FinalGet_ChunksBurst_8013D364(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Collision_Remove_80072078(s32 *);
extern void Collision_Set_80071EA4(s32, s32 *, Obj *);
extern void FinalGet_RumbleStrong_8013D89C(void);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void FinalGet_FloorDebrisSpawn_801407E4(SVECTOR *, s32);
extern void FinalGet_RumbleMid_80140794(void);
extern void FinalGet_ChunksUpdate_8013D4CC(void);
extern void FinalGet_FloorDebrisUpdate_801409D4(void);
extern void FinalGet_ChargeLinesUpdate_8013F06C(Obj *);
extern void FinalGet_OrbsUpdate_801400F4(void);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// // At hp 0 the boss is re-registered as collision type 3 (monkey). The net's capture contact then reaches Game_Transition(0x21), which runs FinalGet_CaptureStart.
void FinalGet_BossPhase2Update_80140FFC(void) {
    Obj *o;
    SVECTOR v10;
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    MATRIX m;
    SVECTOR pad;
    s32 dist;
    s32 dx;
    s32 dz;
    s32 d;
    s32 k;
    s32 w;
    s32 ang;
    s32 i;
    s32 e;
    s32 a;
    s32 b;
    s32 c;

    o = &D_80142338_boss;
    v10.vy = 0;
    D_80142318_bossCenterP2.vx = o->unk24;
    D_80142318_bossCenterP2.vy = o->unk28 - 0x80;
    D_80142318_bossCenterP2.vz = o->unk2C;
    v10.vx = D_800EC2A0_player.posX - D_80142318_bossCenterP2.vx;
    v10.vz = D_800EC2A0_player.posZ - D_80142318_bossCenterP2.vz;
    dist = func_800303E0(func_80030200(&v10, &v10));
    if ((D_80142320_bossCtl.state >= 0x16 && D_80142320_bossCtl.state < 0x19) || (o->unk7C == 0 && D_80142320_bossCtl.unk8 == 0)) {
        if ((D_800EC410_game.frame & 3) == 0) {
            Effect_SpawnFrom_8006974C(0xD0, &D_80142318_bossCenterP2, D_80141F88_fxScripts, 0);
        } else if ((D_800EC410_game.frame & 3) == 2) {
            Effect_SpawnFrom_8006974C(0xD1, &D_80142318_bossCenterP2, D_80141F88_fxScripts, 0);
        }
    }
    if (o->unk7C == 0) {
        if (D_80142323 != 0) {
            if ((*(u32 *)&o->unk78 & 0xFFFFFF) == 5) {
                FinalGet_SetBossAnim_8013F3A4(o, 6);
            }
            FinalGet_StepBossAnim_8013F3DC(o);
            FinalGet_BossDrawScaled_8013DDC4(o);
            Shadow_Draw_8001F624(&o->unk24, -0xA00, 0x40, 0);
        }
        return;
    }
    switch (D_80142321_bossState) {
    case 0x16:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(0x17);
            FinalGet_SetBossAnim_8013F3A4(o, 2);
            o->unk7B = 1;
        }
        break;
    case 0x17:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(0x18);
            FinalGet_SetBossAnim_8013F3A4(o, 3);
            o->unk7B = 1;
        }
        break;
    case 0x18:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(0x19);
            FinalGet_SetBossAnim_8013F3A4(o, 4);
            o->unk7B = 1;
        }
        break;
    case 0x19:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(0x15);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
            FinalGet_ShieldRestore_80140F68(o, &D_80142318_bossCenterP2);
        }
        break;
    case 0x14:
        FinalGet_SetBossAnim_8013F3A4(o, 0);
        o->unk24 += o->unk80;
        o->unk28 += o->unk82;
        o->unk2C += o->unk84;
        o->unk82 += 6;
        if (o->unk28 >= -0xA00) {
            o->unk28 = -0xA00;
            FinalGet_SetBossState_8013F398(0x15);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
            o->unk8E = 0x78;
        }
        break;
    case 0x15:
        FinalGet_SetBossAnim_8013F3A4(o, 0);
        o->unk24 += o->unk9C;
        o->unk2C += o->unk9E;
        o->unk9C = o->unk9C * 7 / 8;
        o->unk9E = o->unk9E * 7 / 8;
        if (((RND() >> 8) & 0x3F) == 0 ||
            (dx = o->unk94 - o->unk24, dz = o->unk98 - o->unk2C, dx * dx + dz * dz < 0x2400)) {
            o->unk96 = 0;
            o->unk94 = ((((RND() >> 8) - 0x80) * 19) >> 1) - 0x100;
            o->unk98 = ((((RND() >> 8) - 0x80) * 19) >> 1) - 0x100;
        }
        if (dist < 0x320) {
            d = o->unk7E * 20;
            e = o->unk92 * 8 + 0x226;
            d += e;
            if (d < 0x190) {
                d = 0x190;
            }
            o->unk80 -= v10.vx / d;
            o->unk84 -= v10.vz / d;
        } else {
            v18.vy = 0;
            v18.vx = o->unk94 - o->unk24;
            v18.vz = o->unk98 - o->unk2C;
            func_80030200(&v18, &v18);
            o->unk80 += v18.vx / 800;
            o->unk84 += v18.vz / 800;
        }
        o->unk80 = (o->unk80 < -0x50) ? -0x50 : (o->unk80 > 0x50) ? 0x50 : o->unk80;
        o->unk84 = (o->unk84 < -0x50) ? -0x50 : (o->unk84 > 0x50) ? 0x50 : o->unk84;
        o->unk24 += o->unk80;
        o->unk2C += o->unk84;
        o->unk80 = o->unk80 * 7 / 8;
        o->unk84 = o->unk84 * 7 / 8;
        v20.vy = 0;
        v20.vx = o->unk24 + 0x100;
        v20.vz = o->unk2C + 0x100;
        if (func_80030200(&v20, &v20) > 0x240000) {
            o->unk24 = ((v20.vx * 3) >> 3) - 0x100;
            o->unk2C = ((v20.vz * 3) >> 3) - 0x100;
        }
        o->unk8C++;
        if (o->unk92 != 0) {
            k = o->unk8C & 0x1F;
            if (k >= 0x10) {
                k = 0x1F - k;
            }
            w = o->unk92 * 10 + 0x32;
            if (!(o->unk90 & 1)) {
                a = k * 4;
                func_8006E614(&D_80142318_bossCenterP2, w + a, 1, ((a + 0x18) << 16) | ((c = (b = k * 2) + 0x18) << 8) | 0x18);
                func_8006E614(&D_80142318_bossCenterP2, w + c, 5, ((b + 0x30) << 16) | ((a + 0x30) << 8) | 0x30);
            }
            if (!(o->unk8C & 2)) {
                Effect_SpawnZigzag_80070BD0(&D_80142318_bossCenterP2, 0, 0, (w >> 1) + k * 4);
            }
            Effect_SpawnFrom_8006974C(0xCE, &D_80142318_bossCenterP2, D_80141F88_fxScripts, 0);
            o->unk44 = w;
        }
        break;
    }
    if (o->unk8E != 0 && D_80142321_bossState == 0x15) {
        if (--o->unk8E == 0 && o->unk92 == 0) {
            FinalGet_ShieldRestore_80140F68(o, &D_80142318_bossCenterP2);
        }
    }
    if (dist < 0x600 && o->unk8E == 0) {
        o->unk8E = 0x14;
        if (FinalGet_OrbSpawn_80140020()) {
            o->unk8E = 0x12C;
            D_80142322_orbLaunchSE = 1;
        } else {
            for (i = 0x10; i > 0; i--) {
                Effect_SpawnFrom_8006974C(0xCD, &D_80142318_bossCenterP2, D_80141F88_fxScripts, 0);
                Effect_Spawn_80069918(0x2E, &D_80142318_bossCenterP2);
            }
        }
        if (--o->unk92 == 0) {
            FinalGet_ShieldBreak_80140F08(o, &D_80142318_bossCenterP2);
            o->unk8E = o->unk7E * 16 + 0x96;
        }
    }
    v20 = o->unk60;
    v28.vy = 0;
    v28.vx = o->unk80;
    v28.vz = o->unk84;
    func_80030200(&v28, &v28);
    if (((v20.vx * v28.vx + v20.vz * v28.vz) >> 12) < 0xFC2) {
        if (v20.vz * v28.vx - v20.vx * v28.vz < 0) {
            ang = -0x71;
        } else {
            ang = 0x71;
        }
        Matrix_Identity_8004639C(&m);
        func_800308B0(ang, &m);
        func_800300D0(&m, &v20, &o->unk60);
        func_80030200(&o->unk60, &o->unk60);
    }
    if (o->unk90 != 0) {
        o->unk90--;
    }
    if ((o->unk50 >> 28) == 0xB && o->unk90 == 0) {
        Collision_GetShape_800721D0(*(u16 *)&o->unk50 & 0xFFF);
        Collision_GetType_80072214(*(u16 *)&o->unk50 & 0xFFF);
        if (o->unk92 == 0) {
            FinalGet_ChunksBurst_8013D364(&D_80142318_bossCenterP2);
            Camera_Shake_80048A20(0);
            Effect_Explosion_8006B450(D_80142318_bossCenterP2.vx, D_80142318_bossCenterP2.vy, D_80142318_bossCenterP2.vz);
            FinalGet_SetBossState_8013F398(0x16);
            FinalGet_SetBossAnim_8013F3A4(o, 1);
            o->unk7B = 1;
            D_80142320_bossCtl.unk4 = 0x1E;
            o->unk90 = 0x78;
            o->unk9C = -v10.vx / 48;
            o->unk9E = -v10.vz / 48;
            Sound_PlaySE_800878D0(0xB3);
            Sound_PlaySE_800878D0(0x6C);
            if (--o->unk7E == 0) {
                o->unk7C = 0;
                Collision_Remove_80072078(&o->unk24);
                FinalGet_SetBossAnim_8013F3A4(o, 5);
                FinalGet_SetBossState_8013F398(0x1A);
                Collision_Set_80071EA4(3, &o->unk24, o);
                o->unk4A = -0x8000;
                o->unk44 = 0x80;
                o->unk48 = 0;
                o->unk46 = 0x100;
            }
            FinalGet_RumbleStrong_8013D89C();
        } else {
            Effect_Spawn_80069918(0x112, &D_80142318_bossCenterP2);
            Effect_Spawn_80069918(0x109, &D_80142318_bossCenterP2);
            Effect_SpawnGlow_8006EDD8(&D_80142318_bossCenterP2, 1, 0x200, 0);
            o->unk90 = 0x18;
            o->unk9C = -v10.vx / 32;
            o->unk9E = -v10.vz / 32;
            Sound_PlaySE_800878D0(0x60);
            Sound_PlaySE_800878D0(0x69);
            FinalGet_FloorDebrisSpawn_801407E4(&D_80142318_bossCenterP2, 0x20);
            if (o->unk92 != 0) {
                o->unk92 -= 2;
                if (o->unk92 <= 0) {
                    FinalGet_ShieldBreak_80140F08(o, &D_80142318_bossCenterP2);
                }
            }
            FinalGet_RumbleMid_80140794();
        }
    }
    if (o->unk7E < 4) {
        Effect_Spawn_80069918(7, &D_80142318_bossCenterP2);
    }
    FinalGet_StepBossAnim_8013F3DC(o);
    FinalGet_BossDrawScaled_8013DDC4(o);
    Shadow_Draw_8001F624(&o->unk24, -0xA00, 0x40, 0);
    FinalGet_ChunksUpdate_8013D4CC();
    FinalGet_FloorDebrisUpdate_801409D4();
    FinalGet_ChargeLinesUpdate_8013F06C(o);
    FinalGet_OrbsUpdate_801400F4();
}
