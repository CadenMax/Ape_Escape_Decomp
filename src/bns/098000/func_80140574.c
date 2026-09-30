#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Obj;

extern Game D_800EC410;
extern Player D_800EC2A0_player;
extern u32 func_800303E0(s32);
extern void func_80140710(s32, s32);
extern void func_801407AC(s32, s32);

s32 func_80140574(Obj *arg0) {
    RoomObj *ent;
    s32 dx, dz;

    switch (arg0->unk2) {
    case 0:
        ent = &D_800EC410.roomObjs[arg0->unk4];
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (func_800303E0(dx * dx + dz * dz) < ent->sizeX) {
            if (D_800EC2A0_player.posY - D_800EC2A0_player.height > ent->y - ent->sizeY) {
                func_80140710(arg0->unk8, arg0->unkA);
                arg0->unk2 = 1;
            }
        }
        break;
    case 1:
        ent = &D_800EC410.roomObjs[arg0->unk4];
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (func_800303E0(dx * dx + dz * dz) > ent->sizeX) {
            func_801407AC(arg0->unk8, arg0->unkA);
            arg0->unk2 = 0;
        }
        break;
    }
    return 0;
}
