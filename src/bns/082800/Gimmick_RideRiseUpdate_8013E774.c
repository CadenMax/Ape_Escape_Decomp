#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[3];
    s16 unk16;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern s32 D_80144630_liftLoopSE;
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Gimmick_ChainRidden_80094B28(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Gimmick_CarryLinked_80094C4C(s32, RoomObj *, s16 *);

// Lift that rises while Spike (or the chain unk8) rides it and sinks back 30 frames after he leaves. Shares one loop-SE handle (D_80144630_liftLoopSE) across all instances.
s32 Gimmick_RideRiseUpdate_8013E774(Arg *arg0) {
    SpawnEntry *e;
    RoomObj *th;

    if (D_800EC410_game.playerMode == 8) {
        return 0;
    }
    if (D_800EC410_game.spawnEntries[18].state == 1) {
        return 0;
    }
    th = &D_800EC410_game.roomObjs[arg0->unk4];
    e = &D_800EC410_game.spawnEntries[arg0->unk16];
    if (e->state == 1) {
        arg0->unk2 = 1;
        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (D_800EC2F8_playerFloorObj == arg0->unk4 || Gimmick_ChainRidden_80094B28(arg0->unk8) != 0) {
        arg0->unk2 = 2;
        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (arg0->unk2 != 4) {
        arg0->unk2 = 3;
        if (D_80144630_liftLoopSE >= 0) {
            Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
            D_80144630_liftLoopSE = -1;
        }
    }
    switch (arg0->unk2) {
    case 0:
        break;
    case 1:
        arg0->unk6 = 0x1E;
        th->y -= arg0->unkC;
        if (th->y < th->baseY) {
            th->y = th->baseY;
            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 2:
        arg0->unk6 = 0x1E;
        D_800EC2A0_player.moveY += arg0->unkE;
        th->y += arg0->unkE;
        if (th->baseY + arg0->unkA < th->y) {
            th->y = th->baseY + arg0->unkA;
            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 3:
        arg0->unk6--;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 4;
        }
        break;
    case 4:
        th->y -= arg0->unkC / 2;
        if (th->y < th->baseY) {
            th->y = th->baseY;
            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    }
    if (arg0->unk2 == 0) {
        return 0;
    }
    if (th->model >= 0) {
        D_800B4E24_roomModels[th->model].posY = th->y;
    }
    if (arg0->unk8 >= 0) {
        Gimmick_CarryLinked_80094C4C(arg0->unk8, th, arg0->unk10);
    }
    return 0;
}
