#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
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
} Actor;

extern Game D_800EC410_game;
extern s16 TiltPanel_UpdateBox_80092404(Actor *, RoomObj *, s32, s32);
extern void RoomModel_RotateByDir_80091CE4(s32, s16, s16);

s32 Gimmick_TriggeredTiltInit_8014090C(Actor *arg0) {
    RoomObj *obj;
    s32 tmp4;
    s32 tmp6;

    obj = D_800EC410_game.roomObjs + arg0->unk4;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    tmp4 = ((u16)obj->z);
    obj->baseZ = tmp4;
    tmp6 = ((u16)obj->sizeX);
    obj->unk32 = tmp6;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = 0;
    obj->shape = TiltPanel_UpdateBox_80092404(arg0, obj, tmp4, tmp6);
    if (arg0->unk8 == 1) {
        RoomModel_RotateByDir_80091CE4(3, arg0->unkC, arg0->unk16);
    } else {
        RoomModel_RotateByDir_80091CE4(2, arg0->unkC, arg0->unk16);
    }
    return 0;
}
