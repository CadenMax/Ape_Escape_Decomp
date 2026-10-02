#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6; // 0x06
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 angleMax;                       // largest tilt angle
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 angleUpStep;                    // added to angle per frame while it rises
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 angleDownStep;                  // subtracted from angle per frame while it falls
    s16 angle;                          // 0x16 SpawnEntry.count slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg0;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_TriggeredTiltUpdate_801409D8(Arg0 *g) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    state = g->state;
    if (state == 1) {
        goto state1;
    }
    if (state < 2) {
        goto done;
    }
    if (state == 3) {
        goto state3;
    }
    goto done;

state1:
    if (g->angle == g->angleUpStep) {
        Sound_PlaySEAt_80087AF8(0xAF, obj);
    }
    g->angle += g->angleUpStep;
    if (g->angleMax < g->angle) {
        g->angle = g->angleMax;
        g->state = 3;
    }
    goto done;

state3:
    g->angle -= g->angleDownStep;
    if (g->angle < 0) {
        g->angle = 0;
        g->state = 0;
        g->unk6 = 0;
    }

done:
    obj->shape = TiltPanel_UpdateBox_80092404(g, obj);
    if (g->angleMax / 2 < g->angle) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }
    if (g->dir == 1) {
        RoomModel_RotateByDir_80091CE4(3, g->model, g->angle);
    } else {
        RoomModel_RotateByDir_80091CE4(2, g->model, g->angle);
    }
    return 0;
}
