#include "ctx.h"
#include "player.h"

typedef struct Obj {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x14];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ u8 pad48[8];
    /* 0x50 */ u32 unk50;
    /* 0x54 */ u8 pad54[0xC];
    /* 0x60 */ SVECTOR unk60;
    /* 0x68 */ u8 pad68[0x12];
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ u8 pad7C[2];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 pad7F;
    /* 0x80 */ s16 unk80;
    /* 0x82 */ s16 unk82;
    /* 0x84 */ s16 unk84;
    /* 0x86 */ s16 unk86;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ s16 unk8A;
    /* 0x8C */ u8 pad8C[4];
    /* 0x90 */ u16 unk90;
} Obj;

typedef struct State {
    u8 unk0;
    u8 state;
    u8 pad2[2];
    s32 unk4;
} State;

typedef struct Start {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Start;

extern Obj D_80142338_boss;
extern State D_80142320_bossCtl;
extern u8 D_80142321_bossState;
extern SVECTOR D_80142310_bossCenter;
extern Start D_80141CC0_teleportPoints[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u8 D_80142100_teleportOutRings[];
extern u8 D_801420AC_burstRing[];
extern u8 D_80142154_teleportInRing[];
extern u8 D_801421A8_chargeRing[];

extern void FinalGet_BossPhase2Update_80140FFC(void);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void FinalGet_SetBossState_8013F398(s8);
extern void FinalGet_SetBossAnim_8013F3A4(Obj *, s32);
extern void FinalGet_LoopSEStart_8013D9B8(s32);
extern void FinalGet_LoopSEStop_8013D9E0(s32);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void FinalGet_EffectBurst_8013DFB0(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void FinalGet_ChargeLinesSpawn_8013EEC0(Obj *, s32);
extern void FinalGet_ShockwaveFire_8013E044(SVECTOR *);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void FinalGet_ChunksBurst_8013D364(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void FinalGet_RumbleStrong_8013D89C(void);
extern void FinalGet_BossPhase2Init_80140E70(void);
extern void Effect_SpawnZigzag_80070BD0(SVECTOR *, s32, s32, s32);
extern void FinalGet_StepBossAnim_8013F3DC(Obj *);
extern void FinalGet_BossDrawScaled_8013DDC4(Obj *);
extern void FinalGet_ShockwaveUpdate_8013E120(void);
extern void FinalGet_ChunksUpdate_8013D4CC(void);
extern void FinalGet_FloorDebrisUpdate_801409D4(void);
extern void FinalGet_ChargeLinesUpdate_8013F06C(Obj *);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void FinalGet_BossUpdate_8013F464(void) {
    Obj *o;
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    s32 i;
    u8 prev;
    s32 r;
    u8 s;

    o = &D_80142338_boss;
    if (D_80142320_bossCtl.unk0 != 0) {
        return;
    }
    if (D_80142320_bossCtl.state >= 0x14) {
        FinalGet_BossPhase2Update_80140FFC();
        return;
    }
    D_80142310_bossCenter.vx = o->unk24;
    D_80142310_bossCenter.vy = o->unk28 - 0x24E;
    D_80142310_bossCenter.vz = o->unk2C;
    if (D_80142320_bossCtl.state != 0x13) {
        v18.vx = D_800EC2A0_player.posX - D_80142310_bossCenter.vx;
        v18.vy = 0;
        v18.vz = D_800EC2A0_player.posZ - D_80142310_bossCenter.vz;
        func_80030200(&v18, &o->unk60);
    }
    switch (D_80142320_bossCtl.state) {
    case 1:
        FinalGet_SetBossAnim_8013F3A4(o, 0);
        if (o->unk89 == 0) {
            if (((RND() >> 8) & 0x3F) == 0) {
                FinalGet_SetBossState_8013F398(0xA);
                FinalGet_SetBossAnim_8013F3A4(o, 2);
                FinalGet_LoopSEStart_8013D9B8(0xAE);
            }
        } else if (o->unk8A != 0) {
            if (--o->unk8A == 0) {
                o->unk89--;
                FinalGet_SetBossState_8013F398(2);
                FinalGet_SetBossAnim_8013F3A4(o, 7);
                o->unk7B = 1;
                D_80142320_bossCtl.unk4 = 0;
                Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, -0x44C, 8);
                Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, -0x1C2, 0);
                for (i = 3; i > 0; i--) {
                    v20.vx = (RND() >> 4) & 0xFF0;
                    v20.vy = (RND() >> 4) & 0xFF0;
                    v20.vz = (RND() >> 4) & 0xFF0;
                    Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_80142100_teleportOutRings, 1, i * 2, &v20);
                }
                Sound_PlaySE_800878D0(0xAD);
                o->unk90 = 0;
            }
        }
        break;
    case 2:
        if (++D_80142320_bossCtl.unk4 >= 0xC) {
            FinalGet_EffectBurst_8013DFB0(&D_80142310_bossCenter);
            FinalGet_SetBossState_8013F398(3);
            Effect_Spawn_80069918(0x112, &D_80142310_bossCenter);
            D_80142320_bossCtl.unk4 = 0;
            Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_801420AC_burstRing, 2, 6, 0);
        }
        break;
    case 3:
        if (++D_80142320_bossCtl.unk4 >= 0x1E) {
            prev = o->unk88;
            do {
                r = (RND() >> 8) & 7;
            } while (prev == r);
            o->unk88 = r;
            o->unk24 = D_80141CC0_teleportPoints[r].x;
            o->unk28 = D_80141CC0_teleportPoints[r].y;
            o->unk2C = D_80141CC0_teleportPoints[r].z;
            D_80142320_bossCtl.unk4 = 0;
            FinalGet_SetBossState_8013F398(4);
            FinalGet_SetBossAnim_8013F3A4(o, 8);
            o->unk7B = 1;
            Sound_PlaySE_800878D0(0xAC);
        }
        break;
    case 4:
        if (++D_80142320_bossCtl.unk4 == 1) {
            Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, 0x400, 8);
            Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, 0x258, 0);
            Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_80142154_teleportInRing, 2, 6, 0);
        }
        if (D_80142320_bossCtl.unk4 >= 0x10) {
            FinalGet_EffectBurst_8013DFB0(&D_80142310_bossCenter);
            FinalGet_SetBossState_8013F398(1);
            o->unk89 = 0;
        }
        break;
    case 10:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(0xB);
            FinalGet_SetBossAnim_8013F3A4(o, 3);
            D_80142320_bossCtl.unk4 = 0x28;
            FinalGet_ChargeLinesSpawn_8013EEC0(o, 1);
        }
        break;
    case 11:
        if (--D_80142320_bossCtl.unk4 == 0) {
            FinalGet_SetBossState_8013F398(0xC);
            FinalGet_SetBossAnim_8013F3A4(o, 4);
            D_80142320_bossCtl.unk4 = 0;
            FinalGet_LoopSEStop_8013D9E0(0xAE);
            FinalGet_LoopSEStart_8013D9B8(0xAF);
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 12:
        D_80142320_bossCtl.unk4++;
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(0xD);
            FinalGet_SetBossAnim_8013F3A4(o, 5);
            D_80142320_bossCtl.unk4 = 0x78;
            Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, 0x136, 0);
            FinalGet_ShockwaveFire_8013E044(&D_80142310_bossCenter);
            Effect_Spawn_80069918(0x112, &D_80142310_bossCenter);
            Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_801420AC_burstRing, 1, 0, &o->unk60);
            FinalGet_LoopSEStop_8013D9E0(0xAF);
            FinalGet_LoopSEStart_8013D9B8(0xB0);
        }
        break;
    case 13:
        if (--D_80142320_bossCtl.unk4 == 0) {
            FinalGet_SetBossState_8013F398(0xE);
            FinalGet_SetBossAnim_8013F3A4(o, 6);
            FinalGet_LoopSEStop_8013D9E0(0xB0);
        }
        break;
    case 14:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(1);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
            o->unk89 = 1;
            o->unk8A = ((RND() >> 8) & 0x1F) + 0x3C;
        }
        break;
    case 18:
        if (o->unk7A == 0) {
            FinalGet_SetBossState_8013F398(1);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
        }
        break;
    case 19:
        o->unk44 = 1;
        o->unk46 = 1;
        v20.vx = D_80142310_bossCenter.vx + ((RND() >> 8) - 0x80);
        v20.vy = D_80142310_bossCenter.vy + (((RND() >> 8) - 0x80) << 1);
        v20.vz = D_80142310_bossCenter.vz + ((RND() >> 8) - 0x80);
        Effect_SpawnSmoke_8006D5A8(&v20);
        Effect_Spawn_80069918(7, &v20);
        if (((RND() >> 8) & 7) == 0) {
            Effect_Spawn_80069918(0x102, &v20);
            Sound_PlaySE_800878D0(0x6C);
        }
        v20.vy = 0;
        v20.vx = -0x100 - o->unk24;
        v20.vz = -0x100 - o->unk2C;
        func_80030200(&v20, &v20);
        o->unk28 += o->unk82;
        o->unk24 += (s16)(v20.vx / 96);
        o->unk2C += (s16)(v20.vz / 96);
        if (o->unk82 < 0x20) {
            o->unk82 += 2;
        }
        o->unk86 = 0;
        if (o->unk28 >= -0x980) {
            v28.vx = o->unk24;
            v28.vy = -0xA40;
            v28.vz = o->unk2C;
            Effect_Explosion_8006B450(v28.vx, -0xA40, v28.vz);
            FinalGet_ChunksBurst_8013D364(&v28);
            Camera_Shake_80048A20(2);
            Sound_PlaySE_800878D0(0x6C);
            FinalGet_RumbleStrong_8013D89C();
            FinalGet_BossPhase2Init_80140E70();
            FinalGet_SetBossState_8013F398(0x14);
            o->unk80 = v20.vx / 128;
            o->unk82 = -0x30;
            o->unk84 = v20.vz / 128;
            o->unk90 = 0;
        }
        break;
    }
    if (D_80142320_bossCtl.state == 0xB || D_80142320_bossCtl.state == 0xC) {
        if (D_80142320_bossCtl.state == 0xB) {
            if (D_80142320_bossCtl.unk4 & 1) {
                v20.vx = (RND() >> 4) & 0xFF0;
                v20.vy = (RND() >> 4) & 0xFF0;
                v20.vz = (RND() >> 4) & 0xFF0;
                Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_801421A8_chargeRing, 1, 0, &v20);
            }
            if ((D_80142320_bossCtl.unk4 & 3) == 0) {
                v20.vx = (RND() >> 4) & 0xFF0;
                v20.vy = (RND() >> 4) & 0xFF0;
                v20.vz = (RND() >> 4) & 0xFF0;
                Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_80142154_teleportInRing, 1, 0, &v20);
            }
        }
        Effect_SpawnZigzag_80070BD0(&D_80142310_bossCenter, 0, 0x101, 0xBB8);
    }
    if (o->unk90 != 0) {
        o->unk90--;
    }
    if ((o->unk50 >> 28) == 0xB) {
        s = D_80142321_bossState;
        if (s == 1 && o->unk90 == 0) {
            FinalGet_ChunksBurst_8013D364(&D_80142310_bossCenter);
            Camera_Shake_80048A20(1);
            if (--o->unk7E == 0) {
                Sound_PlaySE_800878D0(0xB3);
                Sound_PlaySE_800878D0(0x6C);
                FinalGet_SetBossState_8013F398(0x13);
                o->unk82 = -0x1E;
            } else {
                Effect_Explosion_8006B450(D_80142310_bossCenter.vx, D_80142310_bossCenter.vy, D_80142310_bossCenter.vz);
                FinalGet_SetBossState_8013F398(0x12);
                FinalGet_SetBossAnim_8013F3A4(o, 1);
                o->unk7B = s;
                Sound_PlaySE_800878D0(0x6C);
                Sound_PlaySE_800878D0(0xB3);
            }
            o->unk90 = 0xFFFF;
            FinalGet_RumbleStrong_8013D89C();
        } else {
            Effect_Spawn_80069918(0x117, &D_80142310_bossCenter);
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x60);
            FinalGet_RumbleStrong_8013D89C();
            if (o->unk90 < 0x10) {
                o->unk90 = 0x10;
            }
        }
    }
    FinalGet_StepBossAnim_8013F3DC(o);
    FinalGet_BossDrawScaled_8013DDC4(o);
    FinalGet_ShockwaveUpdate_8013E120();
    FinalGet_ChunksUpdate_8013D4CC();
    FinalGet_FloorDebrisUpdate_801409D4();
    FinalGet_ChargeLinesUpdate_8013F06C(o);
}
