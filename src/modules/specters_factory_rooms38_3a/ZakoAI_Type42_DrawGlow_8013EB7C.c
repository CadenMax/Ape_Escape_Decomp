#include "ctx.h"
#include "zako.h"

typedef struct Unk8013EB7C_Sub {
    u16 x;                              // attach point x
    u16 y;                              // attach point y
} Unk8013EB7C_Sub;

extern void Effect_DrawGlow_8006AC50(u16 *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type42_DrawGlow_8013EB7C(Zako *z, s32 flag) {
    u16 pos[3];
    Unk8013EB7C_Sub *sub;

    sub = (Unk8013EB7C_Sub *)z->attach0;
    pos[0] = z->posX;
    pos[1] = sub->y + 0xF0;
    pos[2] = z->posZ;
    Effect_DrawGlow_8006AC50(pos, 2, flag != 0);
}
