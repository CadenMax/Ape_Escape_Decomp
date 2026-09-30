#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    u8  pad0[0x2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8  pad8[0x2];
    u16 unkA;
    u8  padC[0xA];
    u16 unk16;
} Arg;

extern Game D_800EC410_game;
extern s32 TiltPanel_UpdateBox_80092404(Arg *, RoomObj *);

s32 Gimmick_AutoTiltInit_8013E1E4(Arg *arg0) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + arg0->unk4;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = arg0->unkA;
    obj->shape = TiltPanel_UpdateBox_80092404(arg0, obj);
    return 0;
}
