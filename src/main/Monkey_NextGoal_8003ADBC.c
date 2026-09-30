#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DCC {
    u8 unk0[0x88];
    s16 unk88[8][8][8];
} UnkB4DCC;

typedef struct UnkB4DC0 {
    u8 unk0[0x14];
    u8 unk14[4];
} UnkB4DC0;

extern u8 D_800AEC39_monkeyGoalDebug;
extern u8 D_800A4A44_strMonkeyGoal[];
extern u8 D_800A4A68_strMonkeyGoalNode[];
extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DCC *D_800B4DCC_monkeyRoutes;
extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern s16 D_800B4DD8_monkeyNodeCount;

extern void func_800A3800();
extern void Monkey_ClearGoalField_80040810(void);
extern u16 Monkey_Rand_80032E50(void);

// Moves D_800B4DC8_curMonkey on along its patrol route: route length +0xD7,
// current step +0xD8, per-step waits +0xDA[], goal node +0xE6. With the debug
// flag D_800AEC39_monkeyGoalDebug it prints the developers' "goal: id=%d; gnode=%d, grp=%d ->"
// (monkey id +0x7C, goal node, step).
void Monkey_NextGoal_8003ADBC(void) {
    Monkey *p;
    s32 rnd;
    s32 n;
    s32 rem;
    s32 i;
    s16 idx;
    s16 mask;
    s16 temp;

    if (D_800AEC39_monkeyGoalDebug != 0) {
        func_800A3800(D_800A4A44_strMonkeyGoal, D_800B4DC8_curMonkey->id, D_800B4DC8_curMonkey->goalNode, D_800B4DC8_curMonkey->routeStep);
    }
    Monkey_ClearGoalField_80040810();
    if (D_800B4DC8_curMonkey->routeLen != 0) {
        if (D_800B4DC8_curMonkey->waitCount < D_800B4DC8_curMonkey->stepWait[D_800B4DC8_curMonkey->routeStep]) {
            D_800B4DC8_curMonkey->waitCount = D_800B4DC8_curMonkey->waitCount + 1;
        } else {
            D_800B4DC8_curMonkey->waitCount = 1;
            D_800B4DC8_curMonkey->routeStep = (D_800B4DC8_curMonkey->routeStep + 1) % D_800B4DC8_curMonkey->routeLen;
            D_800B4DC8_curMonkey->visitedNodes = 0;
        }
        if (D_800B4DC8_curMonkey->stepWait[D_800B4DC8_curMonkey->routeStep] != 0) {
            rnd = Monkey_Rand_80032E50();
            n = D_800B4DC8_curMonkey->stepWait[D_800B4DC8_curMonkey->routeStep];
            mask = D_800B4DC8_curMonkey->visitedNodes;
            rem = rnd % n;
            idx = rem;
            if ((mask >> rem) & 1) {
                for (i = 0; i < n; i++) {
                    if (((mask >> i) & 1) == 0) {
                        break;
                    }
                }
                idx = i;
                if (i == D_800B4DC8_curMonkey->stepWait[D_800B4DC8_curMonkey->routeStep]) {
                    idx = 0;
                }
            }
            p = D_800B4DC8_curMonkey;
            temp = D_800B4DCC_monkeyRoutes->unk88[p->id][p->routeStep][idx];
            p->visitedNodes |= 1 << idx;
            p->goalNode = temp;
        } else {
            D_800B4DC8_curMonkey->goalNode = (s32)Monkey_Rand_80032E50() % D_800B4DD8_monkeyNodeCount;
        }
    } else {
        D_800B4DC8_curMonkey->goalNode = (s32)Monkey_Rand_80032E50() % D_800B4DD8_monkeyNodeCount;
    }
    D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->goalNode].unk14[D_800B4DC8_curMonkey->nearSlot] = 1;
    D_800B4DC8_curMonkey->spreadCount = 1;
    if (D_800AEC39_monkeyGoalDebug != 0) {
        func_800A3800(D_800A4A68_strMonkeyGoalNode, D_800B4DC8_curMonkey->goalNode, D_800B4DC8_curMonkey->routeStep);
    }
}
