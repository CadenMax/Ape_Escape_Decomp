#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

s32 Gimmick_SquashPairUpdate_8013E52C(SpawnEntry *arg0) {
    RoomObj *a = &D_800EC410_game.roomObjs[arg0->roomObj];
    RoomObj *b = &D_800EC410_game.roomObjs[arg0->unkA];

    switch (arg0->state) {
    case 0:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->state = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk6 += arg0->unkC;
        if ((s16)arg0->unk6 > 0x1000) {
            arg0->unk6 = 0x1000;
            arg0->state = 2;
        }
        goto common;
    case 2:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->state = 3;
        }
        break;
    case 3:
        arg0->unk6 += arg0->unkC;
        if ((s16)arg0->unk6 > 0x2000) {
            arg0->unk6 = 0x2000;
            arg0->state = 4;
            a->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[arg0->unkA];
            a->flags |= 0x8000;
        }
    common:
        if (a->model >= 0) {
            D_800B4E24_roomModels[a->model].frame = arg0->unk6;
        }
        a->sizeY = ((0x2000 - (s16)arg0->unk6) * a->baseY) / 0x2000;
        b->sizeY = ((0x2000 - (s16)arg0->unk6) * b->baseY) / 0x2000;
        break;
    case 4:
        break;
    }
    return 0;
}
