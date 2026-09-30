#include "ctx.h"
#include "monkey.h"

typedef struct StructAEA20 {
    u32 unk0;
    u32 unk4;
} StructAEA20;

typedef struct Struct16C {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} Struct16C;

extern Monkey *D_800B4DC8_curMonkey;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];
extern int Monkey_AnimId_80032EA4(void);

s32 Monkey_ActionRunning_80033A5C(void) {
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    if (((D_800AEA20_monkeyActionInfo[p->action].unk4 >> 2) & 1) != 0) {
        return D_800B4DC8_curMonkey->animFrame <= ((Struct16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk2;
    }
    return p->moveTime <= (s32)p->moveLen;
}
