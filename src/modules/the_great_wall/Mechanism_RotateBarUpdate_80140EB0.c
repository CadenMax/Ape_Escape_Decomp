#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 angle;                          // model rotation, 0 / 0x400 / 0x800, +0x20 per frame while turning
    s16 dir;                            // direction for RoomModel_RotateByDir (picks the rotation axis/sign)
    s16 unkA;
    u16 boxIds;                         // room objects solid at angle 0 (high byte) and at 0x400 (low byte)
    u16 touchIds1;                      // pair of room objects (high/low byte) whose attack-shape hit (RoomObj.contact) starts the turn 0 -> 0x400
    u16 touchIds2;                      // pair of room objects whose attack-shape hit starts the turn 0x400 -> 0x800
    s16 model;                          // room model it turns
} Ctrl;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Mechanism_RotateBarUpdate_80140EB0(Ctrl *ctrl) {
    RoomObj *a;
    RoomObj *b;
    RoomObj *c;
    s32 c0 = ctrl->boxIds >> 8;
    s32 c1 = ctrl->boxIds & 0xFF;
    s32 e0 = ctrl->touchIds1 >> 8;
    s32 e1 = ctrl->touchIds1 & 0xFF;
    s32 g0 = ctrl->touchIds2 >> 8;
    s32 g1 = ctrl->touchIds2 & 0xFF;

    switch (ctrl->state) {
    case 0:
        a = &D_800EC410_game.roomObjs[e0];
        b = &D_800EC410_game.roomObjs[e1];
        if (a->contact >= 0 || b->contact >= 0) {
            ctrl->state = 1;
            a->flags |= 0x8000;
            b->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[c0];
            a->flags |= 0x8000;
            ctrl->angle = 0;

            if (a->contact >= 0) {
                Sound_PlaySEAt_80087AF8(0xB4, a);
            } else {
                Sound_PlaySEAt_80087AF8(0xB4, b);
            }
        }
        break;
    case 1:
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model, ctrl->angle);
        ctrl->angle += 0x20;
        if (ctrl->angle > 0x400) {
            ctrl->state = 2;
            a = &D_800EC410_game.roomObjs[g0];
            a->flags &= 0x7FFF;
            b = &D_800EC410_game.roomObjs[g1];
            b->flags &= 0x7FFF;
            a = &D_800EC410_game.roomObjs[c1];
            a->flags &= 0x7FFF;
        }
        break;
    case 2:
        a = &D_800EC410_game.roomObjs[g0];
        b = &D_800EC410_game.roomObjs[g1];
        if (a->contact >= 0 || b->contact >= 0) {
            ctrl->state = 3;
            a->flags |= 0x8000;
            b->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[c1];
            a->flags |= 0x8000;
            ctrl->angle = 0x400;

            if (a->contact >= 0) {
                Sound_PlaySEAt_80087AF8(0xB4, a);
            } else {
                Sound_PlaySEAt_80087AF8(0xB4, b);
            }
        }
        break;
    case 3:
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model, ctrl->angle);
        ctrl->angle += 0x20;
        if (ctrl->angle > 0x800) {
            ctrl->state = 0;
            a = &D_800EC410_game.roomObjs[e0];
            a->flags &= 0x7FFF;
            b = &D_800EC410_game.roomObjs[e1];
            b->flags &= 0x7FFF;
            a = &D_800EC410_game.roomObjs[c0];
            a->flags &= 0x7FFF;
        }
        break;
    }

    return 0;
}
