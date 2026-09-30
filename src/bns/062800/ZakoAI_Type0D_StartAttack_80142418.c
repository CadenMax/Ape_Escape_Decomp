#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    u8 unk00[4];
    u16 unk04;
} SubB;

extern s32 ZakoAI_Type0D_PlayerInRange_801423E4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_StartAttack_80142418(Zako *z) {
    if (ZakoAI_Type0D_PlayerInRange_801423E4(z) != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = z->animTable[2];
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}
