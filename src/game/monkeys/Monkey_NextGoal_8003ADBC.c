#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DCC {
    u8 unk0[0x88];
    s16 goalNodes[8][8][8];             // [monkey][goal group][8] goal-node candidates, -1-terminated
} UnkB4DCC;

extern u8 D_800AEC39_monkeyGoalDebug;
extern u8 D_800A4A44_strMonkeyGoal[];
extern u8 D_800A4A68_strMonkeyGoalNode[];
extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DCC *D_800B4DCC_monkeyRoutes;
extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern s16 D_800B4DD8_monkeyNodeCount;

extern void printf();
extern void Monkey_ClearGoalField_80040810(void);
extern u16 Monkey_Rand_80032E50(void);

// Picks D_800B4DC8_curMonkey's next goal node (+0xE6): a random entry of the current goal
// group (+0xD8) (if that one was already picked, the first not-yet-picked one; entry 0 if all were), moving to the next group (mod +0xD7) once groupGoalCount[group] goals were taken; a random node
// when there are no groups or the group is empty. With the debug flag D_800AEC39_monkeyGoalDebug it prints the
// developers' "goal: id=%d; gnode=%d, grp=%d ->" (monkey id +0x7C, the old goal node and group) before the pick
// and " gnode=%d, grp=%d" (the new ones) after it.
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
        printf(D_800A4A44_strMonkeyGoal, D_800B4DC8_curMonkey->id, D_800B4DC8_curMonkey->goalNode, D_800B4DC8_curMonkey->goalGroup);
    }

    Monkey_ClearGoalField_80040810();

    if (D_800B4DC8_curMonkey->goalGroupCount != 0) {
        if (D_800B4DC8_curMonkey->groupGoalsTaken < D_800B4DC8_curMonkey->groupGoalCount[D_800B4DC8_curMonkey->goalGroup]) {
            D_800B4DC8_curMonkey->groupGoalsTaken = D_800B4DC8_curMonkey->groupGoalsTaken + 1;
        } else {
            D_800B4DC8_curMonkey->groupGoalsTaken = 1;
            D_800B4DC8_curMonkey->goalGroup = (D_800B4DC8_curMonkey->goalGroup + 1) % D_800B4DC8_curMonkey->goalGroupCount;
            D_800B4DC8_curMonkey->groupPickedMask = 0;
        }

        if (D_800B4DC8_curMonkey->groupGoalCount[D_800B4DC8_curMonkey->goalGroup] != 0) {
            rnd = Monkey_Rand_80032E50();
            n = D_800B4DC8_curMonkey->groupGoalCount[D_800B4DC8_curMonkey->goalGroup];
            mask = D_800B4DC8_curMonkey->groupPickedMask;
            rem = rnd % n;
            idx = rem;

            if ((mask >> rem) & 1) {
                for (i = 0; i < n; i++) {
                    if (((mask >> i) & 1) == 0) {
                        break;
                    }
                }

                idx = i;

                if (i == D_800B4DC8_curMonkey->groupGoalCount[D_800B4DC8_curMonkey->goalGroup]) {
                    idx = 0;
                }
            }

            p = D_800B4DC8_curMonkey;
            temp = D_800B4DCC_monkeyRoutes->goalNodes[p->id][p->goalGroup][idx];
            p->groupPickedMask |= 1 << idx;
            p->goalNode = temp;
        } else {
            D_800B4DC8_curMonkey->goalNode = (s32)Monkey_Rand_80032E50() % D_800B4DD8_monkeyNodeCount;
        }
    } else {
        D_800B4DC8_curMonkey->goalNode = (s32)Monkey_Rand_80032E50() % D_800B4DD8_monkeyNodeCount;
    }

    D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->goalNode].goalField[D_800B4DC8_curMonkey->nearSlot] = 1;
    D_800B4DC8_curMonkey->spreadCount = 1;

    if (D_800AEC39_monkeyGoalDebug != 0) {
        printf(D_800A4A68_strMonkeyGoalNode, D_800B4DC8_curMonkey->goalNode, D_800B4DC8_curMonkey->goalGroup);
    }
}
