#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySE_800878D0(s32);

s32 Mechanism_SlideZUpdate_80140BF4(Mechanism *g) {
    RoomObj *obj;
    s16 newZ;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    if (g->state == 1) {
        g->unk6 += (obj->sizeZ * 2) / g->unkC;
        if ((s16) g->unk6 > obj->sizeZ * 2) {
            g->unk6 = obj->sizeZ * 2;
            g->state = 2;
            Sound_PlaySE_800878D0(0x80);
        }

        newZ = obj->baseZ + g->unk6;
        obj->z = newZ;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posZ = newZ;
        }
    }

    return 0;
}
