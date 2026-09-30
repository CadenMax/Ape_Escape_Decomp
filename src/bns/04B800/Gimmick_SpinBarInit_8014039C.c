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

s32 Gimmick_SpinBarInit_8014039C(Thing *arg0) {
    s32 temp;
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + arg0->unk4;
    temp = arg0->unkC;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (temp >= 0) {
        arg0->unk8 = D_800B4E24_roomModels[temp].posY;
    }
    arg0->unk14 = arg0->unkA;
    if (arg0->unkA == 0) {
        arg0->unk2 = 1;
        D_800B4E24_roomModels[arg0->unkC].areaMask = 0;
        obj->flags |= 0x8000;
        Camera_DisableAllZones_8004BD2C(obj);
    } else {
        arg0->unk14 = Sound_PlayLooped_800879B8(1, 0xB1);
        arg0->unk16 = Sound_PlayLooped_800879B8(1, 0xB2);
    }
    return 0;
}
