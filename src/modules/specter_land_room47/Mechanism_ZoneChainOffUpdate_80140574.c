#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern u32 SquareRoot0(s32);
extern void Mechanism_ChainCollisionOff_80140710(s32, s32);
extern void Mechanism_ChainCollisionOn_801407AC(s32, s32);

s32 Mechanism_ZoneChainOffUpdate_80140574(Mechanism *e) {
    RoomObj *obj;
    s32 dx, dz;

    switch (e->state) {
    case 0:
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        dx = D_800EC2A0_player.posX - obj->x;
        dz = D_800EC2A0_player.posZ - obj->z;
        if (SquareRoot0(dx * dx + dz * dz) < obj->sizeX) {
            if (D_800EC2A0_player.posY - D_800EC2A0_player.height > obj->y - obj->sizeY) {
                Mechanism_ChainCollisionOff_80140710(e->unk8, e->unkA);
                e->state = 1;
            }
        }
        break;
    case 1:
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        dx = D_800EC2A0_player.posX - obj->x;
        dz = D_800EC2A0_player.posZ - obj->z;
        if (SquareRoot0(dx * dx + dz * dz) > obj->sizeX) {
            Mechanism_ChainCollisionOn_801407AC(e->unk8, e->unkA);
            e->state = 0;
        }
        break;
    }

    return 0;
}
