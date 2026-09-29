#include "ctx.h"
typedef struct { s16 p0,state,p4,timer,p8,pA,index,limit,ready; } Actor;
typedef struct { s16 p0,state; char pad[20]; } Entry;
typedef struct { char pad[0x8100]; s32 mode; char p104[0x24]; u16 stage; char p12A[4]; u16 a; char p130[2]; u16 b; char p134[0x8228 - 0x8134]; Entry* entries; } Engine;
typedef struct { char pad[0x24]; s32 x,y,z,vx,vy,vz; } Player;
extern Engine D_800EC410;
extern Player D_800EC2A0_player;
extern s32 D_800EC2CC;
extern void func_800870A8(s32);
extern void func_8009B890(s32);
extern s32 func_8009B880(void);
extern void func_80087534(void);
extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Game_Transition_8005D130(s32,s32,s32);
s32 func_801437E8(Actor* actor) {
    if (D_800EC410.stage == 0x13) return 0;
    switch (actor->state) {
    case 0:
        if (D_800EC2CC <= 0x40) return 0;
        actor->state=1;
        func_800870A8(2);
        func_8009B890(0xC);
        return 0;
    case 1:
        if (func_8009B880() != 0) return 0;
        actor->state=3;
        actor->ready=0;
        func_80087534();
        return 0;
    case 2:
        if (D_800EC2CC <= 0x40) return 0;
        actor->state=3;
        break;
    case 3:
        if (actor->ready != 0) {
            Entry* entry;
            actor->state=4;
            entry=&D_800EC410.entries[actor->index];
            if (entry->state == 4) {
                entry->state=5;
                Sound_PlaySE_800878D0(0xB3);
            }
            EventCam_Start_8004D3BC(0);
            actor->timer=0;
            D_800EC410.mode=7;
            break;
        }
        if (D_800EC2A0_player.z < 0) {
            D_800EC2A0_player.z=0;
            D_800EC2A0_player.vz=0;
        }
        return 0;
    case 4:
        actor->timer++;
        D_800EC410.mode=7;
        if (actor->timer > actor->limit) {
            actor->state=5;
            Game_Transition_8005D130(0x12,D_800EC410.a,D_800EC410.b);
        }
        break;
    case 5: break;
    }
    return 0;
}
