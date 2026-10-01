#include "ctx.h"
#include "zako.h"

typedef struct Sub8013D6F0 {
    char pad0[4];
    u16 anim1Start;                     // animTable[1].start
} Sub8013D6F0;

extern s32 ZakoAI_Type0D_PlayerInRange_8013D6BC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_StartAttack_8013D6F0(Zako *z) {
    if (ZakoAI_Type0D_PlayerInRange_8013D6BC(z) != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((Sub8013D6F0 *)z->animTable)->anim1Start;
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}
