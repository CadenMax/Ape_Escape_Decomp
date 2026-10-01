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
    u16 unkC;
    u16 unkE;
    u16 unk10;
    s16 unk12;
} Ctrl;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_RotateDoorUpdate_80140EB0(Ctrl *ctrl) {
    RoomObj *a;
    RoomObj *b;
    RoomObj *c;
    s32 c0 = ctrl->unkC >> 8;
    s32 c1 = ctrl->unkC & 0xFF;
    s32 e0 = ctrl->unkE >> 8;
    s32 e1 = ctrl->unkE & 0xFF;
    s32 g0 = ctrl->unk10 >> 8;
    s32 g1 = ctrl->unk10 & 0xFF;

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
            ctrl->unk6 = 0;
            if (a->contact >= 0) {
                Sound_PlaySEAt_80087AF8(0xB4, a);
            } else {
                Sound_PlaySEAt_80087AF8(0xB4, b);
            }
        }
        break;
    case 1:
        RoomModel_RotateByDir_80091CE4(ctrl->unk8, ctrl->unk12, ctrl->unk6);
        ctrl->unk6 += 0x20;
        if (ctrl->unk6 > 0x400) {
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
            ctrl->unk6 = 0x400;
            if (a->contact >= 0) {
                Sound_PlaySEAt_80087AF8(0xB4, a);
            } else {
                Sound_PlaySEAt_80087AF8(0xB4, b);
            }
        }
        break;
    case 3:
        RoomModel_RotateByDir_80091CE4(ctrl->unk8, ctrl->unk12, ctrl->unk6);
        ctrl->unk6 += 0x20;
        if (ctrl->unk6 > 0x800) {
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
