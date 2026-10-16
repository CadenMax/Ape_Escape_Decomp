#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    char pad0[0x1C];
    s16 anim7Start;                     // animTable[7].start
    s16 unk1E;
    s16 anim8Start;                     // animTable[8].start
} Sub;

extern void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *, s32);
extern void ZakoAI_Type6A_ToIdle_8013E980(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_SwingNextAnim_8013EE4C(Zako *z) {
    switch (z->anim) {
    case 9:
        z->anim = 8;
        z->animFrame = ((Sub *)z->animTable)->anim8Start;
        z->size = 0xC;
        z->unkDD = 1;
        z->unk8F = 0;
        ZakoAI_Type6A_SetAttachPoints_8013E2A4(z, 1);
        Obj_PlaySE_80055424(z, 0x14);
        break;
    case 8:
        z->unk8F++;
        if (z->unk8F == 1) {
            z->anim = 7;
            z->animFrame = ((Sub *)z->animTable)->anim7Start;
        }
        break;
    case 7:
        ZakoAI_Type6A_ToIdle_8013E980(z);
        break;
    }
}
