#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    char pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Sub;

extern void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *, s32);
extern void ZakoAI_Type6A_ToIdle_8013E980(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_SwingNextAnim_8013EE4C(Zako *arg0) {
    switch (arg0->anim) {
    case 9:
        arg0->anim = 8;
        arg0->animFrame = ((Sub *)arg0->animTable)->unk20;
        arg0->size = 0xC;
        arg0->unkDD = 1;
        arg0->unk8F = 0;
        ZakoAI_Type6A_SetAttachPoints_8013E2A4(arg0, 1);
        Obj_PlaySE_80055424(arg0, 0x14);
        break;
    case 8:
        arg0->unk8F++;
        if (arg0->unk8F == 1) {
            arg0->anim = 7;
            arg0->animFrame = ((Sub *)arg0->animTable)->unk1C;
        }
        break;
    case 7:
        ZakoAI_Type6A_ToIdle_8013E980(arg0);
        break;
    }
}
