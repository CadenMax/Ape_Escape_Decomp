#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 state;
    s16 id;
    s16 blocked;                        // set when the shrink ends with Spike still on the object; stepping on starts no growth while set; cleared when Spike stands on no room object
    s16 growFrames;                     // frames to full height
    s16 growHeight;                     // height added at full growth
    s16 holdFrames;                     // state 2 (held at full height) ends once holdTimer passes it: holdFrames + 1 frames
    s16 loopSE;                         // handle of loop SE 0xB1
    s16 unk10;
    s16 growFrame;                      // growth frame: up in state 1, down in state 3
    s16 prevSizeY;                      // last frame's sizeY; the difference moves Spike and the camera
    s16 holdTimer;                      // frames held at full height (state 2)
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

s32 Mechanism_GrowOnStepUpdate_80141CB4(Anim *self) {
    Scale scale;
    Game *bank;
    RoomObj *obj;
    s16 id;

    bank = &D_800EC410_game;
    id = self->id;
    obj = &bank->roomObjs[id];

    switch (self->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == id && self->blocked == 0) {
            self->state = 1;
            self->blocked = 0;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            self->loopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        } else if (D_800EC2F8_playerFloorObj < 0 && self->blocked != 0) {
            self->blocked = 0;
        }
        break;
    case 1:
        self->growFrame++;
        if (self->growFrames < self->growFrame) {
            self->state = 2;
            self->holdTimer = 0;
            self->growFrame = self->growFrames;
        }
        break;
    case 2:
        self->holdTimer++;
        if (self->holdFrames < self->holdTimer) {
            self->state = 3;
            self->holdTimer = 0;
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 3:
        self->growFrame--;
        if (self->growFrame < 0) {
            self->state = 0;
            self->growFrame = 0;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }

            self->blocked = (D_800EC2F8_playerFloorObj == self->id);
        }
        break;
    }

    obj->sizeY = obj->baseY + (self->growHeight * self->growFrame) / self->growFrames;

    if (D_800EC2A0_player.floorObj == self->id) {
        D_800EC2A0_player.posY += self->prevSizeY - obj->sizeY;
        Camera_MoveCurrent_800476B0(0, (s16)(self->prevSizeY - obj->sizeY), 0);
    }

    self->prevSizeY = obj->sizeY;

    scale.x = scale.z = 0x1000;
    scale.y = (self->growFrame << 12) / self->growFrames;

    if (obj->model >= 0) {
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    }

    return 0;
}
