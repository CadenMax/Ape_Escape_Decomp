#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 turnMax;                        // cap of the accumulated turn (count), twice the box height
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 rate;                           // turn added to count each frame
    s16 turn;                           // 0x16 Mechanism.unk16 slot (other entries read it as count); here the accumulated turn, capped at turnMax
} StructArg0;

// Mechanism init paired with Mechanism_TouchTurnerUpdate_80090ADC in 14 handler tables: sets unk12 = -1, clears rate, turn and state, and sets turnMax = the box's sizeY * 2.
s32 Mechanism_TouchTurnerInit_80090A88(StructArg0 *e) {
    s32 idx;
    RoomObj *table;
    RoomObj *obj;

    idx = e->roomObj;
    table = D_800EC410_game.roomObjs;
    e->unk12 = -1;
    e->rate = 0;
    e->turn = 0;
    e->state = 0;
    obj = (RoomObj *)((u8 *)table + idx * 0x38);
    e->turnMax = (s16) (obj->sizeY * 2);
    return 0;
}
