#include "ctx.h"
#include "zako.h"

typedef struct Unk8013EB7C_Sub {
    u16 unk0;
    u16 unk2;
} Unk8013EB7C_Sub;

extern void Effect_DrawGlow_8006AC50(u16 *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type42_DrawGlow_8013EB7C(Zako *arg0, s32 arg1) {
    u16 sp[3];
    Unk8013EB7C_Sub *sub;

    sub = (Unk8013EB7C_Sub *)arg0->attach0;
    sp[0] = arg0->posX;
    sp[1] = sub->unk2 + 0xF0;
    sp[2] = arg0->posZ;
    Effect_DrawGlow_8006AC50(sp, 2, arg1 != 0);
}
