#include "ctx.h"
#include "game.h"
#include "player.h"
#include "monkey.h"

typedef struct {
    s32 vx, vy, vz;
} Vec3;

typedef struct Unk800BF430 {
    s16 unk0;
    s16 unk2;
    SVECTOR unk4;
    u8 padC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    Vec3 *unk18;
} Unk800BF430;

typedef struct {
    u8 pad[0x100];
    s32 unk100;
    u8 pad104[0x138 - 0x104];
    u16 unk138;
    s16 unk13A;
} Unk800F4410;

extern Unk800BF430 D_800BF430_soundLoops[];
extern Monkey D_800E55C0_monkeys[];
extern Unk800F4410 D_800F4410_gameHi;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern SVECTOR D_800BF748_soundListener;
extern u8 D_800E69C8_camRadarView;
extern s32 Sound_CalcPosVolume_80087D64(SVECTOR *, s16, s16 *);
extern s32 Sound_CalcLoopVolume_80087FB8(Unk800BF430 *, s16 *);
extern s16 Sound_PlayLooped_800879B8(s32, s16);
extern void Sound_StopSE_80088144(s16, s16);
extern void Snd_SetSEVolScale_800A3650(s16, s16, s16);
extern void Sound_UpdateBGMLayers_8008772C(void);

s32 Sound_UpdateLoops_80086944(void) {
    s16 vol[2];
    SVECTOR pos;
    Unk800BF430 *e;
    s16 i;
    s16 type;
    s32 r;
    s32 k;
    s16 one;
    s16 neg;
    SVECTOR *pv;

    if (D_800EC410_game.exitReason.b == 0x18 || D_800E69C8_camRadarView == 1) {
        D_800BF748_soundListener = D_800EC410_game.cameraEye;
    } else {
        D_800BF748_soundListener.vx = D_800EC2A0_player.posX;
        D_800BF748_soundListener.vy = D_800EC2A0_player.posY;
        D_800BF748_soundListener.vz = D_800EC2A0_player.posZ;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_800BF430_soundLoops[i];
        pv = &D_800BF430_soundLoops[i].unk4;
        neg = -1;
        one = 1;
        if (e->unk0 < 0) {
            continue;
        }
        type = e->unk0 & 0xF000;
        if (type == 0x2000) {
            r = Sound_CalcPosVolume_80087D64(&D_800BF430_soundLoops[i].unk4, e->unk10, vol);
            if (r == 0) {
                if (e->unk12 == 0) {
                    continue;
                }
                Sound_StopSE_80088144(e->unk0, e->unk2);
                e->unk12 = 0;
                e->unk2 = neg;
                continue;
            }
            if (e->unk12 != 0) {
                goto play;
            }
            e->unk2 = Sound_PlayLooped_800879B8(1, e->unk0);
            if (e->unk2 >= 0) {
                e->unk12 = one;
            } else {
                e->unk12 = 0;
            }
            continue;
        } else if (type == 0x3000 || type == 0x4000) {
            r = Sound_CalcLoopVolume_80087FB8(e, vol);
            if (r == 0) {
                if (e->unk12 == 0) {
                    continue;
                }
                Sound_StopSE_80088144(e->unk0, e->unk2);
                e->unk12 = 0;
                e->unk2 = neg;
                continue;
            }
            if (e->unk12 != 0) {
                goto play;
            }
            e->unk2 = Sound_PlayLooped_800879B8(1, e->unk0);
            if (e->unk2 >= 0) {
                e->unk12 = one;
            } else {
                e->unk12 = 0;
            }
            continue;
        } else if (type == 0x5000) {
            continue;
        } else if (type == 0x6000) {
            if (D_800F4410_gameHi.unk100 & 2) {
                goto zero;
            }
            pos.vx = D_800E55C0_monkeys[e->unk10].posX;
            pos.vy = D_800E55C0_monkeys[e->unk10].posY;
            pos.vz = D_800E55C0_monkeys[e->unk10].posZ;
            Sound_CalcPosVolume_80087D64(&pos, 0x2000, vol);
            goto play;
        } else if (type == 0x7000) {
            if (D_800F4410_gameHi.unk100 & 4) {
            zero:
                vol[1] = 0;
                vol[0] = 0;
                goto play;
            }
            pos.vx = e->unk18->vx;
            pos.vy = e->unk18->vy;
            pos.vz = e->unk18->vz;
            if (Sound_CalcPosVolume_80087D64(&pos, e->unk10, vol) == 0) {
                if (e->unk12 == 0) {
                    continue;
                }
                Sound_StopSE_80088144(e->unk0, e->unk2);
                e->unk12 = 0;
                e->unk2 = neg;
                continue;
            }
            if (e->unk12 != 0) {
                goto play;
            }
            e->unk2 = Sound_PlayLooped_800879B8(1, e->unk0);
            if (e->unk2 >= 0) {
                e->unk12 = one;
            } else {
                e->unk12 = 0;
            }
            continue;
        } else if (type == 0x1000) {
            if (D_800F4410_gameHi.unk138 == 0) {
                continue;
            }
            vol[0] = 0x1000;
            vol[1] = 0x1000;
        } else {
            continue;
        }
    play:
        if (D_800F4410_gameHi.unk138 - 1 < 4U) {
            k = 0x30 - D_800F4410_gameHi.unk13A;
            vol[0] = k * vol[0] / 48;
            vol[1] = k * vol[1] / 48;
        }
        Snd_SetSEVolScale_800A3650(D_800BF430_soundLoops[i].unk2, vol[0], vol[1]);
    }
    Sound_UpdateBGMLayers_8008772C();
    return 0;
}
