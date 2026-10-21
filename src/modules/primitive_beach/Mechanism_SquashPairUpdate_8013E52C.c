#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

s32 Mechanism_SquashPairUpdate_8013E52C(Mechanism *e) {
    RoomObj *a = &D_800EC410_game.roomObjs[e->roomObj];
    RoomObj *b = &D_800EC410_game.roomObjs[e->unkA];

    switch (e->state) {
    case 0:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            e->state = 1;
            e->unk6 = 0;
        }
        break;
    case 1:
        e->unk6 += e->unkC;
        if ((s16)e->unk6 > 0x1000) {
            e->unk6 = 0x1000;
            e->state = 2;
        }

        goto common;
    case 2:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            e->state = 3;
        }
        break;
    case 3:
        e->unk6 += e->unkC;
        if ((s16)e->unk6 > 0x2000) {
            e->unk6 = 0x2000;
            e->state = 4;
            a->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[e->unkA];
            a->flags |= 0x8000;
        }

    common:
        if (a->model >= 0) {
            D_800B4E24_roomModels[a->model].frame = e->unk6;
        }

        a->sizeY = ((0x2000 - (s16)e->unk6) * a->baseY) / 0x2000;
        b->sizeY = ((0x2000 - (s16)e->unk6) * b->baseY) / 0x2000;
        break;
    case 4:
        break;
    }

    return 0;
}
