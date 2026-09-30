#include "ctx.h"
#include "zako.h"

typedef struct Sub8013E814 {
    char pad0[0x14];
    u16 unk14;
} Sub8013E814;

extern s32 D_80140D40_hittable;

void ZakoAI_Type56_StartSummon_8013E814(Zako *arg0) {
    Sub8013E814 *sub = (Sub8013E814 *)arg0->animTable;
    arg0->state = 3;
    arg0->anim = 5;
    D_80140D40_hittable = 0;
    arg0->animFrame = sub->unk14;
}
