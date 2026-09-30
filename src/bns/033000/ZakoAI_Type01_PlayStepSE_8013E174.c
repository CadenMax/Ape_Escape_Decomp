#include "ctx.h"
#include "zako.h"

typedef struct Node {
    u16 unk0;
    u16 unk2;
} Node;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type01_PlayStepSE_8013E174(Zako *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = arg0->animFrame - ((Node *)arg0->animTable)[arg0->anim].unk0;
    if (temp == arg1) {
        arg1 = 0xAC;
    } else if (temp == arg2) {
        arg1 = 0xAD;
    } else {
        return;
    }
    Obj_PlaySE_80055424(arg0, arg1);
}
