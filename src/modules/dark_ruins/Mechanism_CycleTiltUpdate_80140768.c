#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 angleMax;                       // largest tilt angle
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 angleUpStep;                    // added to angle per frame while it rises
    s16 unk10; // 0x10
    s16 holdFrames;                     // frames held at angle 0
    s16 angleDownStep;                  // subtracted from angle per frame while it falls
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg0;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Mechanism_CycleTiltUpdate_80140768(Arg0 *g) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + g->roomObj;

    switch (g->state) {
    case 0:
        g->angle -= g->angleDownStep;
        if (g->angle < 0) {
            g->angle = 0;
            g->state = 1;
            g->holdTimer = 0;
        }
        break;
    case 1:
        g->holdTimer++;
        if (g->holdFrames < g->holdTimer) {
            g->state = 2;
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }
        break;
    case 2:
        g->angle += g->angleUpStep;
        if (g->angleMax < g->angle) {
            g->angle = g->angleMax;
            g->state = 0;
        }
        break;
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
