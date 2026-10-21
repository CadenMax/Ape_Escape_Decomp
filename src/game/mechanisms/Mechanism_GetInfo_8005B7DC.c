#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 count;                          // MechanismGroup.count
    s16 unk2;
    s16 unk4;
    s16 unk6;
} EntryA;

typedef struct {
    u16 type;                           // the entry's type
    u16 state;                          // the entry's state
    u16 roomObj;                        // the entry's room object
} OutVec;

extern Game D_800EC410_game;

s32 Mechanism_GetInfo_8005B7DC(s16 idx, OutVec *out) {
    s32 i;
    s32 total;

    total = 0;

    for (i = 0; i < D_800EC410_game.mechanismGroupCount; i++) {
        total += ((EntryA *)D_800EC410_game.mechanismGroups)[i].count;
    }

    if (idx >= total) {
        return -1;
    }

    out->type = D_800EC410_game.mechanisms[idx].type;
    out->state = D_800EC410_game.mechanisms[idx].state;
    out->roomObj = D_800EC410_game.mechanisms[idx].roomObj;
    return 0;
}
