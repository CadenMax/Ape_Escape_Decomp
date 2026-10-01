#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;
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
} Ctrl;

extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_FlipGateUpdate_80140EF8(Ctrl *ctrl) {
    RoomObj *obj;

    switch (ctrl->state) {
    case 0:
        obj = &D_800EC410_game.roomObjs[ctrl->unk10];
        if (obj->contact >= 0) {
            ctrl->state = 1;
            obj->flags |= 0x8000;
            obj = &D_800EC410_game.roomObjs[ctrl->unkC];
            obj->flags |= 0x8000;
            ctrl->unk6 = 0;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 1:
        RoomModel_RotateByDir_80091CE4(ctrl->unk8, ctrl->unk14, ctrl->unk6);
        RoomModel_RotateByDir_80091CE4(ctrl->unk8, ctrl->unk16, ctrl->unk6);
        ctrl->unk6 += 0x20;
        if (ctrl->unk6 >= 0x401) {
            ctrl->state = 2;
            obj = &D_800EC410_game.roomObjs[ctrl->unkE];
            obj->flags &= 0x7FFF;
            obj = &D_800EC410_game.roomObjs[ctrl->unk12];
            obj->flags &= 0x7FFF;
        }
        break;
    case 2:
        obj = &D_800EC410_game.roomObjs[ctrl->unk12];
        if (obj->contact >= 0) {
            ctrl->state = 3;
            obj->flags |= 0x8000;
            obj = &D_800EC410_game.roomObjs[ctrl->unkE];
            obj->flags |= 0x8000;
            ctrl->unk6 = 0x400;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 3:
        RoomModel_RotateByDir_80091CE4(ctrl->unk8, ctrl->unk14, ctrl->unk6);
        RoomModel_RotateByDir_80091CE4(ctrl->unk8, ctrl->unk16, ctrl->unk6);
        ctrl->unk6 -= 0x20;
        if (ctrl->unk6 < 0) {
            ctrl->state = 0;
            obj = &D_800EC410_game.roomObjs[ctrl->unkC];
            obj->flags &= 0x7FFF;
            obj = &D_800EC410_game.roomObjs[ctrl->unk10];
            obj->flags &= 0x7FFF;
        }
        break;
    }
    return 0;
}
