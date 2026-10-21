#include "ctx.h"
#include "specterride.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
typedef struct { s16 p0,state,index,timer,start,end,value; } Actor;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern RideSndLoop D_801434C0_rideLoopSE_50AD, D_801434C4_rideLoopSE_50AE;
extern RoomModel *D_800B4E24_roomModels;
extern void SpecterLand_RideStop_801402D8(RoomObj*);
extern void SpecterLand_RideStopSounds_801402F8(void);
extern void Player_SetMode_8007B3D4(s32);
extern s16 SpecterLand_RideRunEmpty_80140374(RoomObj*);
extern void Sound_ScaleSEVolume_80087C7C(s32,s32,s32,s32);
s32 Mechanism_RideArriveUpdate_80140FE0(Actor* actor) {
    RoomObj* entry = &D_800EC410_game.roomObjs[actor->index];

    switch (actor->state) {
    case 0:
        if (actor->start != entry->unk32) break;
        actor->state=1;
        SpecterLand_RideStop_801402D8(entry);
        SpecterLand_RideStopSounds_801402F8();
        Player_SetMode_8007B3D4(0);
        D_800EC2A0_player.posX=entry->x;
        D_800EC2A0_player.posY=entry->y-entry->sizeY;
        D_800EC2A0_player.posZ=entry->z;
        D_800EC2A0_player.moveX=0;
        D_800EC2A0_player.moveY=0;
        D_800EC2A0_player.moveZ=0;
        break;
    case 1:
        if (D_800EC2F8_playerFloorObj == actor->index) break;
        actor->state=3;
        actor->timer=0;
        actor->value=SpecterLand_RideRunEmpty_80140374(entry);
        break;
    case 3:
        if (actor->end != entry->unk32) break;
        actor->state=4;

        if (entry->model >= 0) D_800B4E24_roomModels[entry->model].areaMask=0;
        SpecterLand_RideStop_801402D8(entry);
        actor->timer=60;
        break;
    case 4:
        Sound_ScaleSEVolume_80087C7C(0xAD,D_801434C0_rideLoopSE_50AD.handle,actor->timer,60);
        Sound_ScaleSEVolume_80087C7C(0xAE,D_801434C4_rideLoopSE_50AE.handle,actor->timer,60);

        if (--actor->timer <= 0) {
            actor->state=5;
            SpecterLand_RideStopSounds_801402F8();
        }
        break;
    case 2:
    case 5: break;
    }

    return 0;
}
