#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    u8  pad0[0x2];
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    u8  pad8[0x2];
    u16 angleMax;                       // largest tilt angle
    u8  padC[0xA];
    u16 angle;                          // 0x16 SpawnEntry.count slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg;

extern Game D_800EC410_game;
extern s32 TiltPanel_UpdateBox_80092404(Arg *, RoomObj *);

s32 Gimmick_AutoTiltInit_8013E1E4(Arg *e) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    e->state = 0;
    e->holdTimer = 0;
    e->angle = e->angleMax;
    obj->shape = TiltPanel_UpdateBox_80092404(e, obj);
    return 0;
}
