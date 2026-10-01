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

s32 Gimmick_GrowOnStepUpdate_80141CB4(Anim *self) {
    Scale scale;
    Game *bank;
    RoomObj *obj;
    s16 id;

    bank = &D_800EC410_game;
    id = self->id;
    obj = &bank->roomObjs[id];

    switch (self->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == id && self->unk6 == 0) {
            self->state = 1;
            self->unk6 = 0;
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            self->unkE = Sound_PlayLooped_800879B8(0, 0xB1);
        } else if (D_800EC2F8_playerFloorObj < 0 && self->unk6 != 0) {
            self->unk6 = 0;
        }
        break;
    case 1:
        self->unk12++;
        if (self->unk8 < self->unk12) {
            self->state = 2;
            self->unk16 = 0;
            self->unk12 = self->unk8;
        }
        break;
    case 2:
        self->unk16++;
        if (self->unkC < self->unk16) {
            self->state = 3;
            self->unk16 = 0;
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 3:
        self->unk12--;
        if (self->unk12 < 0) {
            self->state = 0;
            self->unk12 = 0;
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
            self->unk6 = (D_800EC2F8_playerFloorObj == self->id);
        }
        break;
    }

    obj->sizeY = obj->baseY + (self->unkA * self->unk12) / self->unk8;
    if (D_800EC2A0_player.floorObj == self->id) {
        D_800EC2A0_player.posY += self->unk14 - obj->sizeY;
        Camera_MoveCurrent_800476B0(0, (s16)(self->unk14 - obj->sizeY), 0);
    }
    self->unk14 = obj->sizeY;

    scale.x = scale.z = 0x1000;
    scale.y = (self->unk12 << 12) / self->unk8;
    if (obj->model >= 0) {
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
    }
    return 0;
}
