#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
} UnkArg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

s32 func_8013E52C(UnkArg *arg0) {
    RoomObj *a = &D_800EC410.roomObjs[arg0->unk4];
    RoomObj *b = &D_800EC410.roomObjs[arg0->unkA];

    switch (arg0->unk2) {
    case 0:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->unk2 = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk6 += arg0->unkC;
        if ((s16)arg0->unk6 > 0x1000) {
            arg0->unk6 = 0x1000;
            arg0->unk2 = 2;
        }
        goto common;
    case 2:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->unk2 = 3;
        }
        break;
    case 3:
        arg0->unk6 += arg0->unkC;
        if ((s16)arg0->unk6 > 0x2000) {
            arg0->unk6 = 0x2000;
            arg0->unk2 = 4;
            a->flags |= 0x8000;
            a = &D_800EC410.roomObjs[arg0->unkA];
            a->flags |= 0x8000;
        }
    common:
        if (a->model >= 0) {
            D_800B4E24[a->model].unk18 = arg0->unk6;
        }
        a->sizeY = ((0x2000 - (s16)arg0->unk6) * a->baseY) / 0x2000;
        b->sizeY = ((0x2000 - (s16)arg0->unk6) * b->baseY) / 0x2000;
        break;
    case 4:
        break;
    }
    return 0;
}
