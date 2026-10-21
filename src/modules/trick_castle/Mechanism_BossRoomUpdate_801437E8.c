#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"
typedef struct { s16 p0,state,p4,timer,p8,pA,index,limit,ready; } Actor;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 D_800EC2CC_playerPosZ;
extern void Sound_StopAndUnload_800870A8(s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Sound_StartBGM_80087534(void);
extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Game_Transition_8005D130(s32,s32,s32);
s32 Mechanism_BossRoomUpdate_801437E8(Actor* actor) {
    if (D_800EC410_game.gameMode == 0x13) return 0;

    switch (actor->state) {
    case 0:
        if (D_800EC2CC_playerPosZ <= 0x40) return 0;
        actor->state=1;
        Sound_StopAndUnload_800870A8(2);
        Cutscene_Request_8009B890(0xC);
        return 0;
    case 1:
        if (Cutscene_IsActive_8009B880() != 0) return 0;
        actor->state=3;
        actor->ready=0;
        Sound_StartBGM_80087534();
        return 0;
    case 2:
        if (D_800EC2CC_playerPosZ <= 0x40) return 0;
        actor->state=3;
        break;
    case 3:
        if (actor->ready != 0) {
            Mechanism* entry;
            actor->state=4;
            entry=&D_800EC410_game.mechanisms[actor->index];
            if (entry->state == 4) {
                entry->state=5;
                Sound_PlaySE_800878D0(0xB3);
            }

            EventCam_Start_8004D3BC(0);
            actor->timer=0;
            D_800EC410_game.freezeFlags=7;
            break;
        }

        if (D_800EC2A0_player.posZ < 0) {
            D_800EC2A0_player.posZ=0;
            D_800EC2A0_player.moveZ=0;
        }

        return 0;
    case 4:
        actor->timer++;
        D_800EC410_game.freezeFlags=7;

        if (actor->timer > actor->limit) {
            actor->state=5;
            Game_Transition_8005D130(0x12,D_800EC410_game.room,D_800EC410_game.entrance);
        }
        break;
    case 5: break;
    }

    return 0;
}
