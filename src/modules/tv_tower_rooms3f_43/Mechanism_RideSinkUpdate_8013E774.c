#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames before it returns after Spike leaves
    s16 linked;                         // linked spawn entry (-1 = none): ridden chain test and carried entry
    s16 rideLimit;                      // largest y offset from baseY while ridden
    s16 returnStep;                     // subtracted from y per frame on the way back (half in state 4)
    s16 rideStep;                       // added to y (and Spike's moveY) per frame while ridden
    s16 prevPos[3];                     // room object position last carried (Mechanism_CarryLinked prevPos)
    s16 watchEntry;                     // spawn entry whose state 1 sends it back to baseY
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern s32 D_80144630_liftLoopSE;
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Mechanism_ChainRidden_80094B28(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Mechanism_CarryLinked_80094C4C(s32, RoomObj *, s16 *);

// Lift that sinks (y grows, up to rideLimit) while Spike stands on it or its linked chain is ridden,
// and rises back to baseY at half returnStep once a 30-frame timer runs below 0 after he leaves (at full returnStep while the watched entry's state is 1). Does nothing while playerMode is 8 or mechanisms[18].state is 1. Shares one loop-SE handle (D_80144630_liftLoopSE) across all instances.
s32 Mechanism_RideSinkUpdate_8013E774(Arg *g) {
    Mechanism *e;
    RoomObj *obj;

    if (D_800EC410_game.playerMode == 8) {
        return 0;
    }

    if (D_800EC410_game.mechanisms[18].state == 1) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    e = &D_800EC410_game.mechanisms[g->watchEntry];
    if (e->state == 1) {
        g->state = 1;

        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (D_800EC2F8_playerFloorObj == g->roomObj || Mechanism_ChainRidden_80094B28(g->linked) != 0) {
        g->state = 2;

        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (g->state != 4) {
        g->state = 3;

        if (D_80144630_liftLoopSE >= 0) {
            Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
            D_80144630_liftLoopSE = -1;
        }
    }

    switch (g->state) {
    case 0:
        break;
    case 1:
        g->timer = 0x1E;
        obj->y -= g->returnStep;
        if (obj->y < obj->baseY) {
            obj->y = obj->baseY;

            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 2:
        g->timer = 0x1E;
        D_800EC2A0_player.moveY += g->rideStep;
        obj->y += g->rideStep;
        if (obj->baseY + g->rideLimit < obj->y) {
            obj->y = obj->baseY + g->rideLimit;

            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 3:
        g->timer--;
        if (g->timer < 0) {
            g->state = 4;
        }
        break;
    case 4:
        obj->y -= g->returnStep / 2;
        if (obj->y < obj->baseY) {
            obj->y = obj->baseY;

            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    }

    if (g->state == 0) {
        return 0;
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY = obj->y;
    }

    if (g->linked >= 0) {
        Mechanism_CarryLinked_80094C4C(g->linked, obj, g->prevPos);
    }

    return 0;
}
