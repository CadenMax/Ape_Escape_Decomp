#include "ctx.h"
#include "roommodel.h"

typedef struct SubB {
    s8 pad0[4];
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s8 pad6[18];
} SubB;

typedef struct SubC {
    s8 pad0[0xE];
    s16 model;                          // 0x0E RoomObj.model
    s8 pad10[8];
    u16 flags;                          // 0x18 RoomObj.flags
    s8 pad1A[0x1E];
} SubC;

typedef struct BigStruct {
    s8 pad0[0x214];
    SubC *roomObjs;                     // Game.roomObjs seen from D_800F4410_gameHi (+0x8000)
    s8 pad218[0x10];
    SubB *gimmickEntries;                 // Game.gimmickEntries seen from D_800F4410_gameHi (+0x8000)
} BigStruct;

typedef struct ArgStruct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state: 0 armed, 1 done
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 hideEntries[7];                 // up to 7 spawn entries whose room objects are hidden (model areaMask 0, collision off) on the first step; -1 ends the list
} ArgStruct;

extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;
extern BigStruct D_800F4410_gameHi;

s32 Gimmick_StepHideUpdate_801413D8(ArgStruct *e) {
    s32 i;
    SubC *c;
    SubB *b;
    s16 idx;
    s32 id;

    id = e->roomObj;
    if ((e->state == 0) && (D_800EC2F8_playerFloorObj == id)) {
        for (i = 0; i < 7; i++) {
            idx = e->hideEntries[i];
            if (idx < 0) {
                break;
            }
            b = D_800F4410_gameHi.gimmickEntries + idx;
            c = D_800F4410_gameHi.roomObjs + b->roomObj;
            if (c->model >= 0) {
                D_800B4E24_roomModels[c->model].areaMask = 0;
            }
            c->flags = (c->flags & 0xFFF1) | 0x8001;
        }
        e->state = 1;
    }
    return 0;
}
