#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct MyActor {
    s8 pad0[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 unk8;
    s16 carrier;                        // room object it follows (index into roomObjs)
    s16 carrierStartX;                  // the carrier's x copied at init and never updated; every frame Update adds carrier x - this to the object and its model
    s16 carrierStartY;                  // the carrier's y copied at init and never updated; every frame Update adds carrier y - this to the object and its model
    s16 carrierStartZ;                  // the carrier's z copied at init and never updated; every frame Update adds carrier z - this to the object and its model
    s16 unk12;
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0xB2
} MyActor;

typedef struct Vec6 {
    s16 x;
    s16 y;
    s16 z;
    s16 a;
    s16 b;
    s16 c;
} Vec6;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2CC_playerPosZ;
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void Mechanism_HazardBox_80091E04(s32, Vec6 *, s32);

s32 Mechanism_CarriedHazardUpdate_8013F240(MyActor *self, s32 arg1) {
    Vec6 box;
    RoomObj *objs;
    RoomObj *obj;
    RoomObj *carrier;
    s32 kind;

    objs = D_800EC410_game.roomObjs;
    obj = &objs[self->roomObj];
    carrier = &objs[self->carrier];
    obj->x += carrier->x - self->carrierStartX;
    obj->y += carrier->y - self->carrierStartY;
    obj->z += carrier->z - self->carrierStartZ;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += carrier->x - self->carrierStartX;
        D_800B4E24_roomModels[obj->model].posY += carrier->y - self->carrierStartY;
        D_800B4E24_roomModels[obj->model].posZ += carrier->z - self->carrierStartZ;
    }

    Sound_SetSEPosVolume_80087C0C(0xB2, self->loopSE, 0x1000, obj);
    kind = 3;

    if (obj->z < D_800EC2CC_playerPosZ) {
        kind = 2;
    }

    box.x = obj->x;
    box.y = obj->y + obj->sizeY;
    box.z = obj->z;
    box.a = obj->sizeX + 0x60;
    box.b = obj->sizeY * 2;
    box.c = obj->sizeZ + 0x60;
    Mechanism_HazardBox_80091E04(kind, &box, 0x80);
    return 0;
}
