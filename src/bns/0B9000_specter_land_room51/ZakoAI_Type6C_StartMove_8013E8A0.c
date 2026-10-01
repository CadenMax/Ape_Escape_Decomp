#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    u8 pad0[0x10];
    u16 unk10;
    u8 pad12[0xA];
    u16 unk1C;
} SubB;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type6C_SetPathTarget_8013E670(Zako *, s32);
extern void ZakoAI_Type6C_StartLoopSE_8013E22C(Zako *);

void ZakoAI_Type6C_StartMove_8013E8A0(Zako *e) {
    if (Player_WithinXZ_80057114(e->posX, e->posZ, 0x800) != 0) {
        ZakoAI_Type6C_SetPathTarget_8013E670(e, 1);
        e->anim = 7;
        e->flags.w |= 0x40;
        e->animFrame = ((SubB *)e->animTable)->unk1C;
    } else {
        ZakoAI_Type6C_SetPathTarget_8013E670(e, 0);
        e->anim = 4;
        e->flags.w &= ~0x40;
        e->animFrame = ((SubB *)e->animTable)->unk10;
    }
    e->state = 6;
    e->unkA8 = 0;
    ZakoAI_Type6C_StartLoopSE_8013E22C(e);
}
