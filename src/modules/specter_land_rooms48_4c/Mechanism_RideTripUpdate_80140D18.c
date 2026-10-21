#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    char pad0[2];
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 timer;                          // frames since boarding; boardSE stops at 0x21
    char pad8[2];
    s16 stopOfs;                        // stop node = startNode + stopOfs; also the nodes RideTripInit walks to place the car
    s16 startNode;                      // the car's starting path node: entrance 0 copies it from the car (before walking stopOfs nodes), other entrances put the car back on it
} Ent;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RideCar D_800E7940_rideCar;
extern s16 D_800B4E70_rideSEPitch[2];
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern RideSndLoop D_801434C8_boardSE;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_PlayLoopedAddSlot_80088590(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void SpecterLand_RideStop_801402D8(RoomObj *);
extern void SpecterLand_RideStopSounds_801402F8(void);
extern void Player_SetMode_8007B3D4(s32);

s32 Mechanism_RideTripUpdate_80140D18(Ent *e) {
    RoomObj *s;
    s16 idx;

    idx = e->roomObj;
    s = &D_800EC410_game.roomObjs[idx];

    switch (e->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            D_800EC410_game.playerMode = 2;
            s->unk36 = 0;
            s->flags = (s->flags & 0xFFF0) | 2;
            e->state = 1;
            D_801434C8_boardSE.handle = Sound_PlayLooped_800879B8(0, 0xAC);
            D_801434C8_boardSE.active = 1;
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
            D_800B4E70_rideSEPitch[0] = 0x1000;
            D_800B4E70_rideSEPitch[1] = 0x1000;
            D_800E7940_rideCar.prevDist = 0;
            D_800E7940_rideCar.dist = 0;
            e->timer = 0;
        }
        break;
    case 1:
        e->timer = e->timer + 1;
        if ((s16)e->timer >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8_boardSE.handle);
            D_801434C8_boardSE.active = 0;
            D_801434C8_boardSE.handle = -1;
            e->state = 2;
        }
        break;
    case 2:
        if (s->unk22 == e->stopOfs + e->startNode) {
            e->state = 3;
            SpecterLand_RideStop_801402D8(s);
            SpecterLand_RideStopSounds_801402F8();
            Player_SetMode_8007B3D4(0);
            D_800EC2A0_player.posX = s->x;
            D_800EC2A0_player.posY = s->y - s->sizeY;
            D_800EC2A0_player.posZ = s->z;
            D_800EC2A0_player.moveX = 0;
            D_800EC2A0_player.moveY = 0;
            D_800EC2A0_player.moveZ = 0;
        }
        break;
    case 3:
        if (D_800EC2F8_playerFloorObj != idx) {
            e->state = 0;
        }
        break;
    }

    return 0;
}
