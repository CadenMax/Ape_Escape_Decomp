#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Pair {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
} Pair;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);

s32 Gimmick_BreakOnContactUpdate_8013FA8C(Pair *arg0) {
    s16 idx;
    RoomObj *a;
    RoomObj *b;
    s32 dx;
    s32 dy;
    s32 dz;

    idx = arg0->unk0A;
    if (idx >= 0 &&
        (a = D_800EC410_game.roomObjs + arg0->unk04,
         b = D_800EC410_game.roomObjs + idx,
         arg0->unk02 == 0)) {
        dx = b->x - a->x;
        if (((dx < 0) ? -dx : dx) >= a->sizeX) {
            return 0;
        }

        dy = b->z - a->z;
        if (((dy < 0) ? -dy : dy) >= a->sizeZ) {
            return 0;
        }

        dz = b->y - a->y;
        if (((dz < 0) ? -dz : dz) >= a->sizeY + 0x80) {
            return 0;
        }

        arg0->unk02 = 1;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);

        a->flags |= 0x8000;
        if (a->model >= 0) {
            D_800B4E24_roomModels[a->model].areaMask = 0;
        }
        Effect_Break_8006AAC0(a, a->model, 1);

        b->flags |= 0x8000;
        if (b->model >= 0) {
            D_800B4E24_roomModels[b->model].areaMask = 0;
        }
        Effect_Break_8006AAC0(b, b->model, 1);
    }

    return 0;
}
