#include "ctx.h"
#include "zako.h"

typedef struct Sub8013D6F0 {
    char pad0[4];
    u16 unk4;
} Sub8013D6F0;

extern s32 ZakoAI_Type0D_PlayerInRange_8013D6BC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_StartAttack_8013D6F0(Zako *arg0) {
    if (ZakoAI_Type0D_PlayerInRange_8013D6BC(arg0) != 0) {
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = ((Sub8013D6F0 *)arg0->animTable)->unk4;
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
