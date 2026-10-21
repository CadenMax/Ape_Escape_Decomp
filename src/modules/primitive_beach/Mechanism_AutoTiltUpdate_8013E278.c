#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 falls, 1 holds at 0, 2 rises
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    s16 dir;                            // TiltPanel_UpdateBox_80092404 dir, 0-7 (it shapes the box differently for 0-3 / 4-7 and switches on all eight); not read in this file, which always rotates with RotateByDir dir 3
    s16 angleMax;                       // largest tilt angle
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 angleUpStep;                    // added to angle per frame while it rises
    s16 unk10; // 0x10
    s16 holdFrames;                     // frames held at angle 0
    s16 angleDownStep;                  // subtracted from angle per frame while it falls
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg0;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Mechanism_AutoTiltUpdate_8013E278(Arg0 *e) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    switch (e->state) {
    case 0:
        e->angle -= e->angleDownStep;
        if (e->angle < 0) {
            e->angle = 0;
            e->state = 1;
            e->holdTimer = 0;
        }
        break;
    case 1:
        e->holdTimer++;
        if (e->holdFrames < e->holdTimer) {
            e->state = 2;

            if (D_800EC2A0_player.posX >= 0 || D_800EC2A0_player.posZ < -0x7FF) {
                Sound_PlaySEAt_80087AF8(0xB2, obj);
            }
        }
        break;
    case 2:
        e->angle += e->angleUpStep;
        if (e->angleMax < e->angle) {
            e->angle = e->angleMax;
            e->state = 0;
        }
        break;
    }

done:
    obj->shape = TiltPanel_UpdateBox_80092404(e, obj);

    if (e->angleMax / 2 < e->angle) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }

    RoomModel_RotateByDir_80091CE4(3, e->model, e->angle);
    return 0;
}
