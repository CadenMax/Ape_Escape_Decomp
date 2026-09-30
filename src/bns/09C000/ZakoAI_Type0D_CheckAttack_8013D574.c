#include "ctx.h"
#include "zako.h"

typedef struct Sub8013D574 {
    u8 pad0[4];
    u16 unk4;
} Sub8013D574;

extern int ZakoAI_Type0D_PlayerInRange_8013D540(void);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type0D_CheckAttack_8013D574(Zako *arg0) {
    if (ZakoAI_Type0D_PlayerInRange_8013D540() != 0) {
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = ((Sub8013D574 *)arg0->animTable)->unk4;
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
