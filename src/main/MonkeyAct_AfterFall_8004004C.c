#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0x18 - 0x4];
} UnkB4DC0;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern s16 D_800B4DD8_monkeyNodeCount;

extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_NodeLink_8003388C(s16, s16);
extern void Monkey_NodePos_80034F18(u16, Vec3i *);
extern u16 Vec_Distance_800346A4(s32 *, Vec3i *);
extern void Monkey_PushNode_800350A0(s16);
extern void Monkey_SetEdge_8003B694(s16, s16);
extern s32 Monkey_EnterNode_80040DB0(s16);
extern void Monkey_DecideAlert_80037570(void);

void MonkeyAct_AfterFall_8004004C(void) {
    Vec3i pos;
    u16 i;
    u16 best;
    u16 min;
    u16 d;

    min = 60000;
    if (Monkey_ActionRunning_80033A5C() == 0) {
        for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
            if (D_800B4DC0_monkeyNodes[i].unk0 & 0x2000) {
                Monkey_NodePos_80034F18(i, &pos);
                d = Vec_Distance_800346A4(&D_800B4DC8_curMonkey->posX, &pos);
                if (min > d) {
                    best = i;
                    min = d;
                }
            }
        }
        Monkey_PushNode_800350A0(best);
        Monkey_SetEdge_8003B694(D_800B4DC8_curMonkey->nodeHistory[1] = Monkey_NodeLink_8003388C(best, 0), D_800B4DC8_curMonkey->nodeHistory[0]);
        if (Monkey_EnterNode_80040DB0(best) == 0) {
            Monkey_DecideAlert_80037570();
        }
    }
}
