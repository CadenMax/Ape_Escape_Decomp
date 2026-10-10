#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 angle;                          // rotation of both models (RoomModel_RotateByDir angle): Init sets 0 or 0x400; state 1 applies it then adds 0x20 per frame until it passes 0x400 (left at 0x420), state 3 applies it then subtracts 0x20 until it goes below 0 (left at -0x20); a touch resets it to 0 / 0x400
    s16 dir;                            // direction for RoomModel_RotateByDir (picks the rotation axis/sign)
    s16 unkA;
    s16 box0;                           // room object with collision on only at angle 0 (state 0; Init mode 1); collision off (flags bit 15) from the start of the turn to 0x400 until the turn back ends
    s16 box400;                         // room object with collision on only at angle 0x400 (state 2); collision off (flags bit 15) at angle 0 and during both turns
    s16 touchBox0;                      // room object whose contact (RoomObj.contact >= 0) in state 0 starts the turn to 0x400 (SE 0x80); collision on only at angle 0, like box0
    s16 touchBox400;                    // room object whose contact (RoomObj.contact >= 0) in state 2 starts the turn back to 0 (SE 0x80); collision on only at angle 0x400, like box400
    s16 model;                          // first room model turned (RoomModel_RotateByDir idx, D_800B4E24_roomModels index)
    s16 model2;                         // second room model turned with the same dir and angle (the SpawnEntry.unk16 slot)
} Ctrl;

extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_FlipGateUpdate_80140EF8(Ctrl *ctrl) {
    RoomObj *obj;

    switch (ctrl->state) {
    case 0:
        obj = &D_800EC410_game.roomObjs[ctrl->touchBox0];
        if (obj->contact >= 0) {
            ctrl->state = 1;
            obj->flags |= 0x8000;
            obj = &D_800EC410_game.roomObjs[ctrl->box0];
            obj->flags |= 0x8000;
            ctrl->angle = 0;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 1:
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model, ctrl->angle);
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model2, ctrl->angle);
        ctrl->angle += 0x20;
        if (ctrl->angle >= 0x401) {
            ctrl->state = 2;
            obj = &D_800EC410_game.roomObjs[ctrl->box400];
            obj->flags &= 0x7FFF;
            obj = &D_800EC410_game.roomObjs[ctrl->touchBox400];
            obj->flags &= 0x7FFF;
        }
        break;
    case 2:
        obj = &D_800EC410_game.roomObjs[ctrl->touchBox400];
        if (obj->contact >= 0) {
            ctrl->state = 3;
            obj->flags |= 0x8000;
            obj = &D_800EC410_game.roomObjs[ctrl->box400];
            obj->flags |= 0x8000;
            ctrl->angle = 0x400;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 3:
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model, ctrl->angle);
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model2, ctrl->angle);
        ctrl->angle -= 0x20;
        if (ctrl->angle < 0) {
            ctrl->state = 0;
            obj = &D_800EC410_game.roomObjs[ctrl->box0];
            obj->flags &= 0x7FFF;
            obj = &D_800EC410_game.roomObjs[ctrl->touchBox0];
            obj->flags &= 0x7FFF;
        }
        break;
    }
    return 0;
}
