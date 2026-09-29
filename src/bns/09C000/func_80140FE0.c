#include "ctx.h"
typedef struct { s16 x,y,z,p6,height,pA,pC,index; char pad[0x32 - 0x10]; s16 phase; char tail[4]; } Entry;
typedef struct { s16 p0,state,index,timer,start,end,value; } Actor;
typedef struct { char pad[0x8214]; Entry* entries; } Engine;
typedef struct { char pad[0x24]; s32 x,y,z,vx,vy,vz; } Player;
typedef struct { char pad[0x16]; s16 state; char tail[8]; } Item;
extern Engine D_800EC410;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8, D_801434C0, D_801434C4;
extern Item* D_800B4E24;
extern void func_801402D8(Entry*);
extern void func_801402F8(void);
extern void func_8007B3D4(s32);
extern s16 func_80140374(Entry*);
extern void func_80087C7C(s32,s32,s32,s32);
s32 func_80140FE0(Actor* actor) {
    Entry* entry = &D_800EC410.entries[actor->index];
    switch (actor->state) {
    case 0:
        if (actor->start != entry->phase) break;
        actor->state=1;
        func_801402D8(entry);
        func_801402F8();
        func_8007B3D4(0);
        D_800EC2A0_player.x=entry->x;
        D_800EC2A0_player.y=entry->y-entry->height;
        D_800EC2A0_player.z=entry->z;
        D_800EC2A0_player.vx=0;
        D_800EC2A0_player.vy=0;
        D_800EC2A0_player.vz=0;
        break;
    case 1:
        if (D_800EC2F8 == actor->index) break;
        actor->state=3;
        actor->timer=0;
        actor->value=func_80140374(entry);
        break;
    case 3:
        if (actor->end != entry->phase) break;
        actor->state=4;
        if (entry->index >= 0) D_800B4E24[entry->index].state=0;
        func_801402D8(entry);
        actor->timer=60;
        break;
    case 4:
        func_80087C7C(0xAD,D_801434C0,actor->timer,60);
        func_80087C7C(0xAE,D_801434C4,actor->timer,60);
        if (--actor->timer <= 0) {
            actor->state=5;
            func_801402F8();
        }
        break;
    case 2:
    case 5: break;
    }
    return 0;
}
