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
s32 Gimmick_RideRiseUpdate_8013E774(Arg *g) {
    SpawnEntry *e;
    RoomObj *obj;

    if (D_800EC410_game.playerMode == 8) {
        return 0;
    }
    if (D_800EC410_game.spawnEntries[18].state == 1) {
        return 0;
    }
    obj = &D_800EC410_game.roomObjs[g->unk4];
    e = &D_800EC410_game.spawnEntries[g->unk16];
    if (e->state == 1) {
        g->unk2 = 1;
        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (D_800EC2F8_playerFloorObj == g->unk4 || Gimmick_ChainRidden_80094B28(g->unk8) != 0) {
        g->unk2 = 2;
        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (g->unk2 != 4) {
        g->unk2 = 3;
        if (D_80144630_liftLoopSE >= 0) {
            Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
            D_80144630_liftLoopSE = -1;
        }
    }
    switch (g->unk2) {
    case 0:
        break;
    case 1:
        g->unk6 = 0x1E;
        obj->y -= g->unkC;
        if (obj->y < obj->baseY) {
            obj->y = obj->baseY;
            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 2:
        g->unk6 = 0x1E;
        D_800EC2A0_player.moveY += g->unkE;
        obj->y += g->unkE;
        if (obj->baseY + g->unkA < obj->y) {
            obj->y = obj->baseY + g->unkA;
            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 3:
        g->unk6--;
        if (g->unk6 < 0) {
            g->unk2 = 4;
        }
        break;
    case 4:
        obj->y -= g->unkC / 2;
        if (obj->y < obj->baseY) {
            obj->y = obj->baseY;
            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    }
    if (g->unk2 == 0) {
        return 0;
    }
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY = obj->y;
    }
    if (g->unk8 >= 0) {
        Gimmick_CarryLinked_80094C4C(g->unk8, obj, g->unk10);
    }
    return 0;
}
