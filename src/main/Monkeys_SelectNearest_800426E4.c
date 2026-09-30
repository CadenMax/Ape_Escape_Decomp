#include "ctx.h"
#include "monkey.h"

typedef struct Room {
    u8 pad0[0x14];
    u8 unk14[4];
} Room;

extern s16 D_800AEC48_roomMonkeyCount;
extern s16 D_800AEC46_aliveMonkeys;
extern Monkey *D_800B4DC8_curMonkey;
extern Room *D_800B4DC0_monkeyNodes;
extern Monkey *D_800E55B0_nearMonkeys[4];
extern Monkey D_800E55C0_monkeys[];
extern VECTOR D_800EC2C4_playerPosX;

extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern void Monkey_CollisionOff_80033088(void);
extern void Monkey_Init_8003A434(s32, s32, s32);
extern void Monkey_NextGoal_8003ADBC(void);
extern void Monkey_ClearGoalField_80040810(void);

// Measures each uncaught monkey's distance to Spike (+0x210, via
// Vec_Distance_800346A4(&monkey->pos, &player pos)) and keeps the nearest ones (up to
// D_800AEC46_aliveMonkeys, at most 4) in D_800E55B0_nearMonkeys; a monkey pushed out of the
// set drops to state 1. The near set then gets its full per-frame update
// (Monkeys_UpdateNear_80042B88).
void Monkeys_SelectNearest_800426E4(void) {
    s16 sv[4];
    Monkey *save;
    Monkey *m;
    Monkey *mk;
    s16 i;
    s16 n;
    s16 best;
    s32 bestd;
    s32 found;
    s32 e6;
    s32 k;
    s32 d8;

    save = D_800B4DC8_curMonkey;
    if (D_800AEC48_roomMonkeyCount == 0 || D_800AEC46_aliveMonkeys == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        sv[i] = D_800E55B0_nearMonkeys[i]->id;
    }
    for (n = 0; n < D_800AEC48_roomMonkeyCount; n++) {
        mk = &D_800E55C0_monkeys[n];
        if ((u8)(mk->state - 2) < 2) {
            continue;
        }
        D_800B4DC8_curMonkey = mk;
        D_800B4DC8_curMonkey->playerDist = Vec_Distance_800346A4((VECTOR *)&mk->posX, &D_800EC2C4_playerPosX);
        if (D_800B4DC8_curMonkey->state == 4) {
            D_800B4DC8_curMonkey->state = 1;
            Monkey_CollisionOff_80033088();
        }
    }
    for (i = 0; i < 4; i++) {
        D_800E55B0_nearMonkeys[i] = 0;
    }
    for (n = 0; n < D_800AEC48_roomMonkeyCount; n++) {
        bestd = -1000;
        best = -1;
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[n];
        found = 0;
        if ((u8)(D_800B4DC8_curMonkey->state - 2) < 2) {
            continue;
        }
        for (i = 0; i < D_800AEC46_aliveMonkeys; i++) {
            if (D_800E55B0_nearMonkeys[i] == 0) {
                D_800E55B0_nearMonkeys[i] = D_800B4DC8_curMonkey;
                found = 1;
                break;
            }
            if (bestd < D_800E55B0_nearMonkeys[i]->playerDist) {
                bestd = D_800E55B0_nearMonkeys[i]->playerDist;
                best = i;
            }
        }
        if (!found && D_800B4DC8_curMonkey->playerDist < bestd) {
            if (D_800E55B0_nearMonkeys[best]->state != 0) {
                D_800E55B0_nearMonkeys[best]->state = 1;
            }
            D_800E55B0_nearMonkeys[best] = D_800B4DC8_curMonkey;
        }
    }
    for (i = 0; i < D_800AEC46_aliveMonkeys; i++) {
        D_800B4DC8_curMonkey = D_800E55B0_nearMonkeys[i];
        if (D_800B4DC8_curMonkey != 0) {
            k = D_800B4DC8_curMonkey->state;
            Monkey_Init_8003A434(D_800B4DC8_curMonkey->id, 4, i);
            if (k == 0) {
                Monkey_NextGoal_8003ADBC();
            }
        }
    }
    for (i = 0; i < D_800AEC46_aliveMonkeys; i++) {
        m = D_800E55B0_nearMonkeys[i];
        if (m != 0 && sv[i] != m->id) {
            e6 = m->goalNode;
            D_800B4DC8_curMonkey = m;
            d8 = m->routeStep;
            if (e6 == -1) {
                Monkey_NextGoal_8003ADBC();
            } else {
                Monkey_ClearGoalField_80040810();
                D_800B4DC8_curMonkey->goalNode = e6;
                D_800B4DC8_curMonkey->routeStep = d8;
            }
            D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->goalNode].unk14[D_800B4DC8_curMonkey->nearSlot] = 1;
            D_800B4DC8_curMonkey->spreadCount = 1;
        }
    }
    D_800B4DC8_curMonkey = save;
}
