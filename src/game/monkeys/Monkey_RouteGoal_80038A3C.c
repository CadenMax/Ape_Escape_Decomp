#include "ctx.h"

extern void Monkey_UpdateDest_80035494(void);
extern s32 Monkey_ReachedDest_8003518C(void);
extern s16 Monkey_StepTowardGoal_80038140(s16);
extern void Monkey_PushNode_800350A0(s16);
extern s32 Monkey_CheckTurnBack_800386E8(void);

s32 Monkey_RouteGoal_80038A3C(s16 force, s16 arg1) {
    s16 next;

    Monkey_UpdateDest_80035494();

    if ((force != 0) || (Monkey_ReachedDest_8003518C() != 0)) {
        next = Monkey_StepTowardGoal_80038140(arg1);
        if (next == -1) {
            return 0;
        }

        Monkey_PushNode_800350A0(next);
        return 1;
    }

    return Monkey_CheckTurnBack_800386E8();
}
