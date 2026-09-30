#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern u32 func_800303E0(s32);
extern void Gimmick_ChainSetBusy_80140710(s32, s32);
extern void Gimmick_ChainClearBusy_801407AC(s32, s32);

s32 Gimmick_ZoneChainOffUpdate_80140574(SpawnEntry *arg0) {
    RoomObj *ent;
    s32 dx, dz;

    switch (arg0->state) {
    case 0:
        ent = &D_800EC410_game.roomObjs[arg0->roomObj];
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (func_800303E0(dx * dx + dz * dz) < ent->sizeX) {
            if (D_800EC2A0_player.posY - D_800EC2A0_player.height > ent->y - ent->sizeY) {
                Gimmick_ChainSetBusy_80140710(arg0->unk8, arg0->unkA);
                arg0->state = 1;
            }
        }
        break;
    case 1:
        ent = &D_800EC410_game.roomObjs[arg0->roomObj];
        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (func_800303E0(dx * dx + dz * dz) > ent->sizeX) {
            Gimmick_ChainClearBusy_801407AC(arg0->unk8, arg0->unkA);
            arg0->state = 0;
        }
        break;
    }
    return 0;
}
