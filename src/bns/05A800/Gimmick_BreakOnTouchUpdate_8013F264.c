#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Pad_Vibrate_8001418C(s32, s32, s32, Arg *);
extern void Effect_Break_8006AAC0(RoomObj *, s16, s32);
extern void Camera_Shake_80048A20(s32);

s32 Gimmick_BreakOnTouchUpdate_8013F264(Arg *arg0) {
    RoomObj *e;
    s16 idx;

    e = D_800EC410_game.roomObjs + arg0->unk04;
    if (arg0->unk02 == 0 && e->contact >= 0 && (e->contact & 0x700) == 0x700) {
        e->flags |= 0x8000;
        arg0->unk02 = 1;
        Pad_Vibrate_8001418C(0, 1, 3, arg0);
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
            Effect_Break_8006AAC0(e, e->model, 1);
            Camera_Shake_80048A20(0);
        }
    }
    return 0;
}
