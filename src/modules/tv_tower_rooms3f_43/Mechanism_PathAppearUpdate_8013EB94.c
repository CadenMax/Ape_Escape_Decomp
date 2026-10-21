#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj8013EB94 {
    u8 pad0[2];
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since the signal; appears at 11
    u8 pad8[2];
    s16 watchEntry;                     // spawn entry whose state 1 starts the object (< 0 = none)
    s16 endStep;                        // RoomObj.unk32 step count at which the path run stops (Init fast-forwards to it with Mechanism_PathSkipNode)
    s16 useSE;                          // > 0: loop SE 0xB1 while it runs, plus SE 0x9B when it starts and when it stops
    u8 pad10[4];
    s16 loopSE;                         // loop SE 0xB1 handle
} Obj8013EB94;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Mechanism_PathAppearUpdate_8013EB94(Obj8013EB94 *g) {
    RoomObj *obj;
    Mechanism *e;
    s32 state;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        if (g->watchEntry >= 0) {
            e = &D_800EC410_game.mechanisms[g->watchEntry];
            state = e->state;
            if (state == 1) {
                g->state = state;
                g->timer = 0;
            }
        }
        break;
    case 1:
        g->timer = g->timer + 1;
        if (g->timer >= 0xB) {
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->state = 2;

            if (g->useSE > 0) {
                g->loopSE = Sound_PlayLooped_800879B8(0, 0xB1);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    case 2:
        if (obj->unk32 >= g->endStep) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 3;

            if (g->useSE > 0) {
                Sound_StopSE_80088144(0xB1, g->loopSE);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    }

    return 0;
}
