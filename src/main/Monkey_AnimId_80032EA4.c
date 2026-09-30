#include "ctx.h"
#include "monkey.h"

typedef struct Struct4DB0 {
    u8 pad0[0x4];
    s16 unk4;
    u8 pad6[0x82];
} Struct4DB0;

typedef struct StructAEA20 {
    s32 unk0;
    s32 unk4;
} StructAEA20;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct4DB0 *D_800B4DB0_monParams;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];

s32 Monkey_AnimId_80032EA4(void) {
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    if (((p->action == 3) || (p->action == 8)) && (D_800B4DB0_monParams[p->id].unk4 == 0)) {
        return 0;
    }
    p = D_800B4DC8_curMonkey;
    if ((p->action >= 0x32) && (p->action <= 0x34)) {
        return p->nodeAnim;
    }
    return D_800AEA20_monkeyActionInfo[p->action].unk0;
}
