#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 shown and moving
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 timer;                          // frames counted up in state 0; past delay the model is shown and the object runs
    s16 delay;                          // frames before the model appears (areaMask 0xFFFF) and the room object switches to mode 2 (running)
} Arg0;

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Mechanism_DelayedMoverUpdate_80141090(Arg0 *e) {
    RoomObj *obj;
    s16 model;
    u16 count;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    if (e->state == 0) {
        count = e->timer + 1;
        e->timer = count;

        if (e->delay < (s16)count) {
            e->state = 1;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFFU;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
    }

    return 0;
}
