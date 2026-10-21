#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide
    u16 scale;
    s16 step;
    s16 limit;
} EntityA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySE_800878D0(s32);

s32 Mechanism_SlideXUpdate_8013F400(EntityA *g) {
    RoomObj *obj;
    Mechanism *trigger;
    s16 x;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        trigger = &D_800EC410_game.mechanisms[g->watchEntry];
        if (trigger->state == 1) {
            g->state = 1;
            g->unk6 = 0;
        }
        break;
    case 1:
        if (g->unk6 % (g->limit / 4) == 0) {
            Sound_PlaySE_800878D0(0xAE);
        }

        g->unk6 += g->step;
        if (g->limit < g->unk6) {
            g->state = 2;
            g->unk6 = g->limit;
        }

        x = obj->baseX + g->scale * (u16)g->unk6;
        obj->x = x;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posX = x;
        }
        break;
    case 2:
        break;
    }

    return 0;
}
