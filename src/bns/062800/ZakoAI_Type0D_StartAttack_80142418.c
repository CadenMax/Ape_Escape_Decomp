#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    u8 unk00[4];
    u16 unk04;
} SubB;

extern s32 ZakoAI_Type0D_PlayerInRange_801423E4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_StartAttack_80142418(Zako *arg0) {
    if (ZakoAI_Type0D_PlayerInRange_801423E4(arg0) != 0) {
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = arg0->animTable[2];
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
