#include "ctx.h"
#include "game.h"
#include "player.h"
#include "monkey.h"

typedef struct {
    s32 vx, vy, vz;
} Vec3;

typedef struct Unk800BF430 {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    SVECTOR pos;                        // source position (SVECTOR; Sound_CalcPosVolume input)
    u8 padC[4];
    s16 rangeOrMonkey;                  // Sound_CalcPosVolume range for types 0x2000/0x7000 (room loops copy their range here); for type 0x6000 the D_800E55C0_monkeys index (Monkey_Draw / Monkey_StartFly pass curMonkey->id via Sound_StartLoop)
    s16 playing;                        // 1 while the handle plays, 0 after it is stopped or failed to start
    s16 slot;                           // own index in the table; -1 = free
    s16 quietStart;                     // 1 = Sound_PlayLooped(1, ...) started it through Snd_PlaySEEx at volume 1/1 (of 0x1000), and Sound_SetLoopsAudible(1) leaves its volume alone; only plain (type 0) ids store it; 16 of the 25 files that call Sound_PlayLooped(1, ...) also call Sound_SetSEPosVolume
    Vec3 *posPtr;                       // position the sound follows (type 0x7000)
} Unk800BF430;

typedef struct {
    u8 pad[0x100];
    s32 freezeFlags;                    // Game.freezeFlags (0x8100)
    u8 pad104[0x138 - 0x104];
    u16 transitionKind;                 // Game.transitionKind (0x8138)
    s16 transitionTimer;                // Game.transitionTimer (0x813A)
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

    if (D_800EC410_game.transitionReq.b == 0x18 || D_800E69C8_camRadarView == 1) {
        D_800BF748_soundListener = D_800EC410_game.cameraEye;
    } else {
        D_800BF748_soundListener.vx = D_800EC2A0_player.posX;
        D_800BF748_soundListener.vy = D_800EC2A0_player.posY;
        D_800BF748_soundListener.vz = D_800EC2A0_player.posZ;
    }

    for (i = 0; i < 0x18; i++) {
        e = &D_800BF430_soundLoops[i];
        // pv is never read; it puts the loop-invariant base setup ahead of the -1/1 constants, needed for the byte match
        pv = &D_800BF430_soundLoops[i].pos;
        neg = -1;
        one = 1;

        if (e->id < 0) {
            continue;
        }

        type = e->id & 0xF000;
        if (type == 0x2000) {
            r = Sound_CalcPosVolume_80087D64(&D_800BF430_soundLoops[i].pos, e->rangeOrMonkey, vol);
            if (r == 0) {
                if (e->playing == 0) {
                    continue;
                }

                Sound_StopSE_80088144(e->id, e->handle);
                e->playing = 0;
                e->handle = neg;
                continue;
            }

            if (e->playing == 0) {
                e->handle = Sound_PlayLooped_800879B8(1, e->id);
                if (e->handle >= 0) {
                    e->playing = one;
                } else {
                    e->playing = 0;
                }

                continue;
            }
        } else if (type == 0x3000 || type == 0x4000) {
            r = Sound_CalcLoopVolume_80087FB8(e, vol);
            if (r == 0) {
                if (e->playing == 0) {
                    continue;
                }

                Sound_StopSE_80088144(e->id, e->handle);
                e->playing = 0;
                e->handle = neg;
                continue;
            }

            if (e->playing == 0) {
                e->handle = Sound_PlayLooped_800879B8(1, e->id);
                if (e->handle >= 0) {
                    e->playing = one;
                } else {
                    e->playing = 0;
                }

                continue;
            }
        } else if (type == 0x5000) {
            continue;
        } else if (type == 0x6000) {
            if (D_800F4410_gameHi.freezeFlags & 2) {
                vol[1] = 0;
                vol[0] = 0;
            } else {
                pos.vx = D_800E55C0_monkeys[e->rangeOrMonkey].posX;
                pos.vy = D_800E55C0_monkeys[e->rangeOrMonkey].posY;
                pos.vz = D_800E55C0_monkeys[e->rangeOrMonkey].posZ;
                Sound_CalcPosVolume_80087D64(&pos, 0x2000, vol);
            }
        } else if (type == 0x7000) {
            if (D_800F4410_gameHi.freezeFlags & 4) {
                vol[1] = 0;
                vol[0] = 0;
            } else {
                pos.vx = e->posPtr->vx;
                pos.vy = e->posPtr->vy;
                pos.vz = e->posPtr->vz;

                if (Sound_CalcPosVolume_80087D64(&pos, e->rangeOrMonkey, vol) == 0) {
                    if (e->playing == 0) {
                        continue;
                    }

                    Sound_StopSE_80088144(e->id, e->handle);
                    e->playing = 0;
                    e->handle = neg;
                    continue;
                }

                if (e->playing == 0) {
                    e->handle = Sound_PlayLooped_800879B8(1, e->id);
                    if (e->handle >= 0) {
                        e->playing = one;
                    } else {
                        e->playing = 0;
                    }

                    continue;
                }
            }
        } else if (type == 0x1000) {
            if (D_800F4410_gameHi.transitionKind == 0) {
                continue;
            }

            vol[0] = 0x1000;
            vol[1] = 0x1000;
        } else {
            continue;
        }

        if (D_800F4410_gameHi.transitionKind - 1 < 4U) {
            k = 0x30 - D_800F4410_gameHi.transitionTimer;
            vol[0] = k * vol[0] / 48;
            vol[1] = k * vol[1] / 48;
        }

        Snd_SetSEVolScale_800A3650(D_800BF430_soundLoops[i].handle, vol[0], vol[1]);
    }

    Sound_UpdateBGMLayers_8008772C();
    return 0;
}
