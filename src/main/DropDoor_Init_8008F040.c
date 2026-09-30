#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 DropDoor_Init_8008F040(SpawnEntry *arg0) {
    RoomObj *p;
    s16 t;

    p = &D_800EC410_game.roomObjs[arg0->roomObj];
    p->baseX = p->x;
    p->baseY = p->y;
    p->baseZ = p->z;
    if (arg0->type == 1) {
        t = arg0->unk8;
        if (t == 0xA || t == 0xC) {
            arg0->unkE = p->sizeX * 2;
            arg0->unk10 = p->sizeZ + 0x400;
        } else {
            arg0->unkE = p->sizeX + 0x400;
            arg0->unk10 = p->sizeZ * 2;
        }
        if (arg0->unkC != 0) {
            arg0->state = 0;
            arg0->unk6 = p->sizeY;
        } else {
            arg0->state = 3;
            arg0->unk6 = 0;
        }
    } else if (arg0->unkC == 0) {
        arg0->state = 4;
        arg0->unk6 = 0;
    } else {
        arg0->state = 1;
        arg0->unk6 = p->sizeY;
        if (p->model >= 0) {
            D_800B4E24_roomModels[p->model].posY -= p->sizeY;
        }
        p->y -= p->sizeY;
        if (p->model >= 0) {
            D_800B4E24_roomModels[p->model].areaMask = 0;
        }
    }
    return 0;
}
