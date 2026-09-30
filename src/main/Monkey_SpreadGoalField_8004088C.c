#include "ctx.h"
#include "monkey.h"

typedef struct Room {
    u8 pad0[0xA];
    u8 unkA;
    u8 padB;
    u16 *unkC;
    u8 pad10[4];
    u8 unk14[4];
} Room;

extern s16 D_800B4DD8_monkeyNodeCount;
extern Room *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_CanTakeLink_80037EAC(s32, s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void Monkey_SpreadGoalField_8004088C(void) {
    Monkey *p;
    u8 *e;
    s32 flag;
    s32 i;
    s32 j;
    s32 cnt;
    u16 d;
    s32 k;
    s32 v;
    s16 m;

    flag = 0;
    p = D_800B4DC8_curMonkey;
    if ((p->flags.w >> 27) & 1) {
        if (D_800B4DC0_monkeyNodes[p->nodeHistory[0]].unk14[p->nearSlot] != 0) {
            return;
        }
        if (D_800B4DC0_monkeyNodes[p->nodeHistory[1]].unk14[p->nearSlot] != 0) {
            return;
        }
        p->flags.w &= 0xF7FFFFFF;
        flag = 1;
    }
    D_800B4DC8_curMonkey->goalAge++;
    D_800B4DC8_curMonkey->flags.w &= 0xF7FFFFFF;
    if ((u16)D_800B4DC8_curMonkey->goalAge % 2 == 1 && flag == 0) {
        for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
            if (D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot] != 0) {
                D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot] = MAX(MIN(D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot] + 1, 0xFF), 1);
            }
        }
        return;
    }
    D_800B4DC8_curMonkey->flags.w &= 0xF7FFFFFF;
    cnt = 0;
    for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
        if (D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot] == 0) {
            for (j = 0; j < D_800B4DC0_monkeyNodes[i].unkA; j++) {
                d = D_800B4DC0_monkeyNodes[i].unkC[j];
                k = d & 0x3FFF;
                if (D_800B4DC0_monkeyNodes[k].unk14[D_800B4DC8_curMonkey->nearSlot] >= 2 && (d & 0x4000) && Monkey_CanTakeLink_80037EAC(i, k)) {
                    cnt++;
                    D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot] = 1;
                }
            }
        }
    }
    D_800B4DC8_curMonkey->spreadCount = cnt;
    if (cnt == 0) {
        m = 0;
        D_800B4DC8_curMonkey->flags.w |= 0x08000000;
        for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
            v = D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot];
            if (v < m) {
                v = m;
            }
            m = v;
        }
    }
}
