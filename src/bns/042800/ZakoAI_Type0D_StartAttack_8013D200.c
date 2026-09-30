#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D200Sub {
    char unk0[4];
    u16 unk4;
} Unk8013D200Sub;

extern s32 ZakoAI_Type0D_PlayerInRange_8013D1CC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_StartAttack_8013D200(Zako *arg0) {
    if (ZakoAI_Type0D_PlayerInRange_8013D1CC(arg0) != 0) {
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = ((Unk8013D200Sub *)arg0->animTable)->unk4;
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
