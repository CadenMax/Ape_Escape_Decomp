#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct MyActor {
    s8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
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
extern void Gimmick_HazardBox_80091E04(s32, Vec6 *, s32);

s32 Gimmick_CarriedHazardUpdate_8013F240(MyActor *self, s32 arg1) {
    Vec6 box;
    RoomObj *objs;
    RoomObj *obj;
    RoomObj *carrier;
    s32 kind;

    objs = D_800EC410_game.roomObjs;
    obj = &objs[self->unk4];
    carrier = &objs[self->unkA];
    obj->x += carrier->x - self->unkC;
    obj->y += carrier->y - self->unkE;
    obj->z += carrier->z - self->unk10;
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += carrier->x - self->unkC;
        D_800B4E24_roomModels[obj->model].posY += carrier->y - self->unkE;
        D_800B4E24_roomModels[obj->model].posZ += carrier->z - self->unk10;
    }
    Sound_SetSEPosVolume_80087C0C(0xB2, self->unk14, 0x1000, obj);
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
    Gimmick_HazardBox_80091E04(kind, &box, 0x80);
    return 0;
}
