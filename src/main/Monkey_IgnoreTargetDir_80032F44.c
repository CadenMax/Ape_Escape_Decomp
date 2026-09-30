#include "ctx.h"
#include "monkey.h"

typedef struct Struct800B4DC0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct800B4DC0;

extern Struct800B4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern u16 Monkey_Rand_80032E50(void);

// Counts down unkD4; true on nodes with flag 0x100000, while unkD4 > 0, or at random (3%, then unkD4 = 4). Node routing then ignores the target direction (cone rcos(0)).
s32 Monkey_IgnoreTargetDir_80032F44(void) {
    if (D_800B4DC8_curMonkey->unkD4 > 0) {
        D_800B4DC8_curMonkey->unkD4--;
    }
    if ((D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].unk0 & 0x100000) || (D_800B4DC8_curMonkey->unkD4 > 0)) {
        return 1;
    }
    if ((u16)(Monkey_Rand_80032E50() % 100) < 3) {
        D_800B4DC8_curMonkey->unkD4 = 4;
        return 1;
    }
    return 0;
}
