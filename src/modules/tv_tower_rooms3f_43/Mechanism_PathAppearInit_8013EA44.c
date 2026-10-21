#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 watchEntry;                     // spawn entry whose state 1 starts the object (< 0 = none)
    s16 endStep;                        // RoomObj.unk32 step count at which the path run stops (Init fast-forwards to it with Mechanism_PathSkipNode)
    s16 useSE;                          // > 0: loop SE 0xB1 while it runs, plus SE 0x9B when it starts and when it stops (Update)
} Arg8013EA44;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Mechanism_PathSkipNode_8013ED24(RoomObj *);
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 Mechanism_PathAppearInit_8013EA44(Arg8013EA44 *g) {
    SVECTOR scale;
    RoomObj *obj;
    Mechanism *e;
    s32 idx;
    s32 slot;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    idx = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }

    slot = g->watchEntry;
    g->unk6 = 0;

    if (slot < 0) {
        goto fail;
    }

    e = &D_800EC410_game.mechanisms[slot];
    if (e->state != 1) {
        goto fail;
    }

    idx = obj->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
    }

    g->state = 3;
    // tested at the top on every pass (a plain while loop gets rotated); needed for the byte match
    while (1) {
        if (obj->unk32 >= g->endStep) {
            break;
        }

        Mechanism_PathSkipNode_8013ED24(obj);
    }

    if (obj->model >= 0) {
        scale.vx = 0x1000;
        scale.vy = 0x1000;
        scale.vz = 0x1000;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    }

    return 0;
fail:
    g->state = 0;
    return 0;
}
