#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 unkA;
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 angle;                          // 0x16 SpawnEntry.count slot; here the tilt angle (RoomModel_RotateByDir angle)
} Actor;

extern Game D_800EC410_game;
extern s16 TiltPanel_UpdateBox_80092404(Actor *, RoomObj *, s32, s32);
extern void RoomModel_RotateByDir_80091CE4(s32, s16, s16);

s32 Gimmick_TriggeredTiltInit_8014090C(Actor *g) {
    RoomObj *obj;
    s32 tmp4;
    s32 tmp6;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    tmp4 = ((u16)obj->z);
    obj->baseZ = tmp4;
    tmp6 = ((u16)obj->sizeX);
    obj->unk32 = tmp6;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    g->state = 0;
    g->unk6 = 0;
    g->angle = 0;
    obj->shape = TiltPanel_UpdateBox_80092404(g, obj, tmp4, tmp6);
    if (g->dir == 1) {
        RoomModel_RotateByDir_80091CE4(3, g->model, g->angle);
    } else {
        RoomModel_RotateByDir_80091CE4(2, g->model, g->angle);
    }
    return 0;
}
