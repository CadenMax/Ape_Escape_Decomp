#include "ctx.h"
#include "zako.h"

typedef struct Sub8013D574 {
    u8 pad0[4];
    u16 anim1Start;                     // animTable[1].start
} Sub8013D574;

extern int ZakoAI_Type0D_PlayerInRange_8013D540(void);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type0D_CheckAttack_8013D574(Zako *z) {
    if (ZakoAI_Type0D_PlayerInRange_8013D540() != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((Sub8013D574 *)z->animTable)->anim1Start;
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}
