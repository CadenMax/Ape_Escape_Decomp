#include "ctx.h"
#include "zako.h"

typedef struct SubEntity {
    u8 pad0[0x10];
    u16 unk10;
} SubEntity;

extern s32 D_80140D40_hittable;
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void ZakoAI_Type39_StopLoopSE_8013F490(Zako *);

void ZakoAI_Type39_StartTurn_8013F5F8(Zako *arg0) {
    arg0->state = 3;
    arg0->anim = 4;
    D_80140D40_hittable = 0;
    arg0->animFrame = ((SubEntity *)arg0->animTable)->unk10;
    Zako_LoadModel_80052058(arg0, 0x56);
    ZakoAI_Type39_StopLoopSE_8013F490(arg0);
}
