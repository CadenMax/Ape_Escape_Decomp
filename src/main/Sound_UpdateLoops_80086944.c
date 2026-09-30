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
    s16 sp10[2];
    SVECTOR sp18;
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
            r = Sound_CalcPosVolume_80087D64(&D_800BF430_soundLoops[i].unk4, e->unk10, sp10);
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
            r = Sound_CalcLoopVolume_80087FB8(e, sp10);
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
            sp18.vx = D_800E55C0_monkeys[e->unk10].posX;
            sp18.vy = D_800E55C0_monkeys[e->unk10].posY;
            sp18.vz = D_800E55C0_monkeys[e->unk10].posZ;
            Sound_CalcPosVolume_80087D64(&sp18, 0x2000, sp10);
            goto play;
        } else if (type == 0x7000) {
            if (D_800F4410_gameHi.unk100 & 4) {
            zero:
                sp10[1] = 0;
                sp10[0] = 0;
                goto play;
            }
            sp18.vx = e->unk18->vx;
            sp18.vy = e->unk18->vy;
            sp18.vz = e->unk18->vz;
            if (Sound_CalcPosVolume_80087D64(&sp18, e->unk10, sp10) == 0) {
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
            sp10[0] = 0x1000;
            sp10[1] = 0x1000;
        } else {
            continue;
        }
    play:
        if (D_800F4410_gameHi.unk138 - 1 < 4U) {
            k = 0x30 - D_800F4410_gameHi.unk13A;
            sp10[0] = k * sp10[0] / 48;
            sp10[1] = k * sp10[1] / 48;
        }
        Snd_SetSEVolScale_800A3650(D_800BF430_soundLoops[i].unk2, sp10[0], sp10[1]);
    }
    Sound_UpdateBGMLayers_8008772C();
    return 0;
}
