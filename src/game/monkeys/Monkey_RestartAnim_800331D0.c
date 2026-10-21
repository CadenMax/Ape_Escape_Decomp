#include "ctx.h"
#include "monkey.h"

typedef struct AnimEntry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u32 unk4;
} AnimEntry;

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];
extern int Monkey_AnimId_80032EA4(void);

void Monkey_RestartAnim_800331D0(void) {
    Monkey *p;
    int idx;

    idx = Monkey_AnimId_80032EA4();
    p = D_800B4DC8_curMonkey;
    p->animFrame = ((AnimEntry *)p->animTable)[idx].start;

    if (((D_800AEA20_monkeyActionInfo[p->action].flags >> 2) & 1) == 0) {
        p->actionTime = 0;
    }
}
