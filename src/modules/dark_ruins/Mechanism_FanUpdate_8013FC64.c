#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames into the ramp up / hold; counts down during the ramp down
    s16 watchEntry;                     // spawn entry whose state 1 starts the fan (-1 = none)
    s16 watchEntry2;                    // second spawn entry whose state 1 starts the fan (-1 = none)
    s16 model;                          // room model spun about z (D_800B4E24_roomModels index)
    s16 topSpeed;               // 0x0E spin speed (degrees per frame) at full power
    s16 rampFrames;             // 0x10 frames to ramp up / down
    s16 holdFrames;             // 0x12 frames held at topSpeed
    s16 angle;                          // spin angle in degrees (wraps at 360)
    s16 pushAtTop;              // 0x16 room object unk1C (area push strength) at topSpeed
} Ctrl;

extern Game D_800EC410_game;
extern s32 D_801413E8_fanSe;
extern RoomModel *D_800B4E24_roomModels;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141240_fanPuffEffect[];

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void RotMatrixZYX(SVECTOR *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)

// A fan: while either linked entry (watchEntry / watchEntry2; in room 0x0C floor switches: in the game Spike landing on switch 0 started it, ledger 2026-10-09-ingame-tests-round4 S5 dr-fan-cam) is in state 1 it
// ramps the spin up over rampFrames, holds topSpeed for holdFrames and ramps down, spinning room model `model` about z
// with loop SE 0xAD and puff effects. Room object unk1C = spd * pushAtTop / topSpeed is the push strength that
// RoomObjKind09_AreaPush_8008A590 multiplies: in room 0x0C's data the fan box (object 0x16) is a kind-9 area box, kind word
// 0x309. The game's help text names it (PAL .bin 0x2A34AA / 0x2A34DD, room 0x0C's letter, message 23): the
// monkey turns on the fan if they see you, and the wind is strong enough to blow you away.
s32 Mechanism_FanUpdate_8013FC64(Ctrl *c) {
    SVECTOR rot;
    SVECTOR pos;
    RoomObj *obj;
    RoomModel *node;
    s32 a, b;
    s32 spd;
    u16 t;

    obj = &D_800EC410_game.roomObjs[c->roomObj];

    if (c->watchEntry >= 0) {
        a = D_800EC410_game.mechanisms[c->watchEntry].state;
    }

    if (c->watchEntry2 >= 0) {
        b = D_800EC410_game.mechanisms[c->watchEntry2].state;
    }

    if (a == 1 || b == 1) {
        if (c->state == 2) {
            c->timer = 0;
        } else {
            c->state = 1;

            if (D_801413E8_fanSe < 0) {
                D_801413E8_fanSe = Sound_PlayLooped_800879B8(1, 0xAD);
            }
        }
    }

    pos.vz = 0x1400;
    pos.vx = (RAND0() - 0x80) * 3 - 0x300;
    pos.vy = (RAND0() - 0x80) * 3 - 0xC00;

    switch (c->state) {
    case 0:
        spd = 0;
        break;
    case 1:
        if (c->rampFrames < ++c->timer) {
            spd = c->topSpeed;
            c->timer = 0;
            c->state = 2;
            break;
        }

        spd = c->topSpeed * c->timer / c->rampFrames;
        Sound_SetSEPosVolume_80087C0C(0xAD, D_801413E8_fanSe, 0x1000, &D_800B4E24_roomModels[c->model].posX);
        Effect_SpawnFrom_8006974C(0xC9, &pos, D_80141240_fanPuffEffect, 0);
        break;
    case 2:
        spd = c->topSpeed;

        if (c->holdFrames < ++c->timer) {
            c->state = 3;
            c->timer = c->rampFrames;
        }

        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240_fanPuffEffect, 0);
        break;
    case 3:
        if (--c->timer < 0) {
            spd = 0;
            c->timer = 0;
            c->state = 0;
            Sound_StopSE_80088144(0xAD, D_801413E8_fanSe);
            D_801413E8_fanSe = -1;
            break;
        }

        spd = c->topSpeed * c->timer / c->rampFrames;
        Sound_SetSEPosVolume_80087C0C(0xAD, D_801413E8_fanSe, 0x1000, &D_800B4E24_roomModels[c->model].posX);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240_fanPuffEffect, 0);
        break;
    }

    c->angle += spd;
    if (c->angle > 360) {
        c->angle -= 360;
    }

    rot.vy = 0;
    rot.vx = 0;
    rot.vz = (c->angle << 12) / 360;
    node = (RoomModel *)((c->model << 5) + (u32)D_800B4E24_roomModels);
    if ((*node->model & 0xF) == 3) {
        RotMatrixZYX(&rot, node->rotOrMtx);
    }

    obj->unk1C = spd * c->pushAtTop / c->topSpeed;
    return 0;
}
