#include "ctx.h"

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 dir;                            // 0x08 direction 0-7 read by TiltPanel_UpdateBox
    s16 angleMax;                       // 0x0A largest tilt; reaching it ends the tilt (state 2)
    s16 model;                          // 0x0C room model tilted (RoomModel_RotateByDir idx)
    s16 angleStep;                      // 0x0E added to the angle each frame in state 1 (TiltPanel's angleStep, at +0x12, is subtracted instead)
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 angle;                          // 0x16 Mechanism.unk16 slot; the tilt angle
} Actor;

typedef struct Sub {
    u8 pad0[0x10];
    s16 shape;                          // 0x10 RoomObj.shape
    s16 unk12;
    s16 colFlags;                       // 0x14 RoomObj.colFlags
    u8 pad16[0x22];
} Sub;

extern struct BigThing {
    u8 pad0[0x8214];
    Sub *roomObjs;                      // 0x8214 Game.roomObjs
} D_800EC410_game;

extern void Sound_PlaySE_800878D0(s32);
extern s16 TiltPanel_UpdateBox_80092404(Actor *, Sub *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Mechanism_TiltOnceUpdate_80141084(Actor *a) {
    Sub *s;

    s = &D_800EC410_game.roomObjs[a->roomObj];

    if (a->state == 1) {
        if (a->angle == 0) {
            Sound_PlaySE_800878D0(0xB8);
        }

        a->angle += a->angleStep;
        if (a->angleMax < a->angle) {
            a->angle = a->angleMax;
            a->state = 2;
        }
    }

    s->shape = TiltPanel_UpdateBox_80092404(a, s);

    if (a->angleMax / 2 >= a->angle) {
        s->colFlags = 6;
    } else {
        s->colFlags = 0xE;
    }

    RoomModel_RotateByDir_80091CE4(7, a->model, a->angle);
    return 0;
}
