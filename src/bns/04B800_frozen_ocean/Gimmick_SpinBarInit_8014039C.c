#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Thing;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_DisableAllZones_8004BD2C(RoomObj *);
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_SpinBarInit_8014039C(Thing *self) {
    s32 model;
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + self->unk4;
    model = self->unkC;
    self->unk2 = 0;
    self->unk6 = 0;
    if (model >= 0) {
        self->unk8 = D_800B4E24_roomModels[model].posY;
    }
    self->unk14 = self->unkA;
    if (self->unkA == 0) {
        self->unk2 = 1;
        D_800B4E24_roomModels[self->unkC].areaMask = 0;
        obj->flags |= 0x8000;
        Camera_DisableAllZones_8004BD2C(obj);
    } else {
        self->unk14 = Sound_PlayLooped_800879B8(1, 0xB1);
        self->unk16 = Sound_PlayLooped_800879B8(1, 0xB2);
    }
    return 0;
}
