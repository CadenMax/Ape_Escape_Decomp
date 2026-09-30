#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 state;
    s16 id;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Anim;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_MoveCurrent_800476B0(s32, s32, s32);
extern void Matrix_FromScale_800147F0(Scale *, void *);

s32 Gimmick_GrowOnStepUpdate_80141CB4(Anim *arg0) {
    Scale sc;
    Game *bank;
    RoomObj *obj;
    s16 id;

    bank = &D_800EC410_game;
    id = arg0->id;
    obj = &bank->roomObjs[id];

    switch (arg0->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == id && arg0->unk6 == 0) {
            arg0->state = 1;
            arg0->unk6 = 0;
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            arg0->unkE = Sound_PlayLooped_800879B8(0, 0xB1);
        } else if (D_800EC2F8_playerFloorObj < 0 && arg0->unk6 != 0) {
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk12++;
        if (arg0->unk8 < arg0->unk12) {
            arg0->state = 2;
            arg0->unk16 = 0;
            arg0->unk12 = arg0->unk8;
        }
        break;
    case 2:
        arg0->unk16++;
        if (arg0->unkC < arg0->unk16) {
            arg0->state = 3;
            arg0->unk16 = 0;
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 3:
        arg0->unk12--;
        if (arg0->unk12 < 0) {
            arg0->state = 0;
            arg0->unk12 = 0;
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
            arg0->unk6 = (D_800EC2F8_playerFloorObj == arg0->id);
        }
        break;
    }

    obj->sizeY = obj->baseY + (arg0->unkA * arg0->unk12) / arg0->unk8;
    if (D_800EC2A0_player.floorObj == arg0->id) {
        D_800EC2A0_player.posY += arg0->unk14 - obj->sizeY;
        Camera_MoveCurrent_800476B0(0, (s16)(arg0->unk14 - obj->sizeY), 0);
    }
    arg0->unk14 = obj->sizeY;

    sc.x = sc.z = 0x1000;
    sc.y = (arg0->unk12 << 12) / arg0->unk8;
    if (obj->model >= 0) {
        Matrix_FromScale_800147F0(&sc, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
    }
    return 0;
}
