#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 angleMax;                       // largest tilt angle
    s16 pad0C[5]; // 0x0C
    s16 angle;                          // 0x16 SpawnEntry.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Actor;

extern Game D_800EC410_game;
extern s16 TiltPanel_UpdateBox_80092404(Actor *, RoomObj *);

s32 Gimmick_CycleTiltInit_801406D4(Actor *g) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    g->state = 0;
    g->holdTimer = 0;
    g->angle = g->angleMax;
    obj->shape = TiltPanel_UpdateBox_80092404(g, obj);
    return 0;
}
