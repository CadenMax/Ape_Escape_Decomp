#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D200Sub {
    char unk0[4];
    u16 unk4;
} Unk8013D200Sub;

extern s32 ZakoAI_Type0D_PlayerInRange_8013D1CC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_StartAttack_8013D200(Zako *z) {
    if (ZakoAI_Type0D_PlayerInRange_8013D1CC(z) != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((Unk8013D200Sub *)z->animTable)->unk4;
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}
