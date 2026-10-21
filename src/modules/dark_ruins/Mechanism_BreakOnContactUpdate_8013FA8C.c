#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Pair {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 armed, 1 broken
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06;
    s16 unk08;
    s16 roomObj2;                       // the second room object: both break when it comes within roomObj's x/z half-sizes and within sizeY + 0x80 in y (-1 = none)
} Pair;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);

// Breaks two room objects once room object roomObj2 comes within roomObj's x/z half-sizes and sizeY + 0x80 in y (state 1, camera shake, pad vibration; both get flags 0x8000, their models hidden and Effect_Break).
// Seen in the running game in room 0x0B: the block with the green hand print and the floor panel it sits in burst apart
// and leave a hole (experiments/runtime/verify/2026-10-09-ingame-tests-round4/S5-verdicts.tsv; ledger bns.03E000 8013FA8C). It gets there by falling off the walkway's end after Spike pushes it: Mechanism_ToppleUpdate_8013F6FC tips it over the edge first, but with Topple stubbed the pushed block still slides off upright, falls onto the panel and breaks it (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_BreakOnContactUpdate_8013FA8C(Pair *g) {
    s16 idx;
    RoomObj *a;
    RoomObj *b;
    s32 dx;
    s32 dz;
    s32 dy;

    idx = g->roomObj2;
    if (idx >= 0 &&
        (a = D_800EC410_game.roomObjs + g->roomObj,
         b = D_800EC410_game.roomObjs + idx,
         g->state == 0)) {
        dx = b->x - a->x;
        if (((dx < 0) ? -dx : dx) >= a->sizeX) {
            return 0;
        }

        dz = b->z - a->z;
        if (((dz < 0) ? -dz : dz) >= a->sizeZ) {
            return 0;
        }

        dy = b->y - a->y;
        if (((dy < 0) ? -dy : dy) >= a->sizeY + 0x80) {
            return 0;
        }

        g->state = 1;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);

        a->flags |= 0x8000;

        if (a->model >= 0) {
            D_800B4E24_roomModels[a->model].areaMask = 0;
        }

        Effect_Break_8006AAC0(a, a->model, 1);

        b->flags |= 0x8000;

        if (b->model >= 0) {
            D_800B4E24_roomModels[b->model].areaMask = 0;
        }

        Effect_Break_8006AAC0(b, b->model, 1);
    }

    return 0;
}
