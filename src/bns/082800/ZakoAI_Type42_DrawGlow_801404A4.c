#include "ctx.h"
#include "zako.h"

typedef struct SubA {
    s16 unk0;
    u16 unk2;
} SubA;

extern void Effect_DrawGlow_8006AC50(void *, s32, s32);

void ZakoAI_Type42_DrawGlow_801404A4(Zako *arg0, s32 arg1) {
    u16 sp[3];
    SubA *p;

    p = (SubA *)arg0->attach0;
    sp[0] = arg0->posX;
    sp[1] = p->unk2 + 0xF0;
    sp[2] = arg0->posZ;
    Effect_DrawGlow_8006AC50(sp, 2, arg1 != 0);
}
