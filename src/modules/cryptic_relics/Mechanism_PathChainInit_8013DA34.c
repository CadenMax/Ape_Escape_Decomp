#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntA {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;                           // 0 hides the room model (areaMask 0) until the chain starts it (PathChainStart / PathChainUpdate show it only when this is 0)
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;                          // start state: copied to state at init; 1 shows the model and puts the box in mode 2 (running); Mechanisms_RestoreStates_8005AF6C writes it from the saved state (1 if the chain was in state 3 when Spike left) (seen in PCSX-Redux, in-game tests round 14)
    s16 unk16;
} EntA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_PathChainInit_8013DA34(EntA *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->state = e->unk14;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    if (e->unk14 == 1) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }

        obj->flags = (obj->flags & 0xFFF0) | 2;
    }

    return 0;
}
