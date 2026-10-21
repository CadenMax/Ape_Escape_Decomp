#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // 0x06 frames counted up in state 0 (see DelayedAppearUpdate)
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Mechanism init for D_800AF948_mechanismTables[0x37]/[0x67] entry 1. It sets the box mode (flags low nibble) to 1, hides the model (areaMask 0), and sets state 0 and timer 0.
s32 Mechanism_DelayedAppearInit_80140E68(Arg *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->timer = 0;
    model = obj->model;
    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }

    return 0;
}
