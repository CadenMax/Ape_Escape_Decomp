#include "ctx.h"
#include "zako.h"

typedef struct SubEntity {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} SubEntity;

extern s32 D_80140D40_hittable;
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void ZakoAI_Type39_StopLoopSE_8013F490(Zako *);

void ZakoAI_Type39_StartTurn_8013F5F8(Zako *z) {
    z->state = 3;
    z->anim = 4;
    D_80140D40_hittable = 0;
    z->animFrame = ((SubEntity *)z->animTable)->anim4Start;
    Zako_SetTypeModel_80052058(z, 0x56);
    ZakoAI_Type39_StopLoopSE_8013F490(z);
}
