#include "ctx.h"
#include "zako.h"

typedef struct Sub8013E814 {
    char pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
} Sub8013E814;

extern s32 D_80140D40_hittable;

void ZakoAI_Type56_StartSummon_8013E814(Zako *z) {
    Sub8013E814 *sub = (Sub8013E814 *)z->animTable;
    z->state = 3;
    z->anim = 5;
    D_80140D40_hittable = 0;
    z->animFrame = sub->anim5Start;
}
