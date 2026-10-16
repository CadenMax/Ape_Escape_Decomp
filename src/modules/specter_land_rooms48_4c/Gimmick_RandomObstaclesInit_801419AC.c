#include "ctx.h"
#include "roommodel.h"

typedef struct {
    u8 pad0[0xE];
    s16 model;                          // 0x0E RoomObj.model
    u8 pad10[0x8];
    u16 flags;                          // 0x18 RoomObj.flags (bit 15 = collision off)
    u8 pad1A[0x38 - 0x1A];
} E38;

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    u8 pad4[0x6];
    s16 obstacleObj;                    // room object of the obstacle entry, hidden (flags bit 15, model areaMask 0) with the entry
    u8 padC[0x18 - 0xC];
} E18;

typedef struct {
    u8 pad0[0x214];
    E38 *roomObjs;                      // Game.roomObjs (D_800F4410_gameHi + 0x214 = 0x800EC410 + 0x8214)
    u8 pad218[0x10];
    E18 *gimmickEntries;                  // Game.gimmickEntries (0x8228)
} Tables;

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 entryCount;                     // number of candidate obstacle entries (spawn entries 1..entryCount)
    s16 keepCount;                      // obstacles left in place; the other entryCount - keepCount go to state 3
} Ctrl;

extern Tables D_800F4410_gameHi;
extern RoomModel *D_800B4E24_roomModels;
extern u16 D_800AE9D0_rand1;

// Room 0x4A randomises its obstacles: keeps keepCount of the entryCount obstacle entries (spawn entries 1..entryCount); the others go to state 3 (which RideObstacleUpdate ignores) and their obstacleObj is hidden. The first loop indexes gimmickEntries with b[i] (still -1) instead of the new index, so its reset of state goes to entry -1.
s32 Gimmick_RandomObstaclesInit_801419AC(Ctrl *p) {
    s16 a[20];
    s16 b[20];
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    E18 *e;
    E38 *t;

    for (i = 0; i < 20; i++) {
        b[i] = -1;
        a[i] = -1;
    }
    for (i = 0; i < p->entryCount; i++) {
        a[i] = i + 1;
        e = &D_800F4410_gameHi.gimmickEntries[b[i]];
        e->state = 0;
    }
    for (i = 0; i < p->entryCount - p->keepCount; i++) {
        r = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) % (p->entryCount - i);
        k = 0;
        for (j = 0; j < p->entryCount; j++) {
            if (a[j] >= 0) {
                if (r == k) {
                    k = j;
                    break;
                }
                k++;
            }
        }
        b[i] = a[k];
        a[k] = -1;
    }
    for (i = 0; i < p->entryCount - p->keepCount; i++) {
        if (b[i] >= 0) {
            e = &D_800F4410_gameHi.gimmickEntries[b[i]];
            e->state = 3;
            if (e->obstacleObj >= 0) {
                t = &D_800F4410_gameHi.roomObjs[e->obstacleObj];
                t->flags |= 0x8000;
                if (t->model >= 0) {
                    D_800B4E24_roomModels[t->model].areaMask = 0;
                }
            }
        }
    }
    return 0;
}
