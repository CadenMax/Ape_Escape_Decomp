#include "ctx.h"
#include "monkey.h"

typedef struct Struct16C {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u32 unk4;
} Struct16C;

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];
extern int Monkey_AnimId_80032EA4(void);

s32 Monkey_ActionRunning_80033A5C(void) {
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    if (((D_800AEA20_monkeyActionInfo[p->action].flags >> 2) & 1) != 0) {
        return D_800B4DC8_curMonkey->animFrame <= ((Struct16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end;
    }

    return p->actionTime <= (s32)p->actionLen;
}
