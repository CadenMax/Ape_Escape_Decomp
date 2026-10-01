#include "ctx.h"
#include "zako.h"

typedef struct Node {
    u16 unk0;
    u16 unk2;
} Node;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type01_PlayStepSE_8013E174(Zako *z, s32 arg1, s32 arg2) {
    s32 frame;

    frame = z->animFrame - ((Node *)z->animTable)[z->anim].unk0;
    if (frame == arg1) {
        arg1 = 0xAC;
    } else if (frame == arg2) {
        arg1 = 0xAD;
    } else {
        return;
    }
    Obj_PlaySE_80055424(z, arg1);
}
