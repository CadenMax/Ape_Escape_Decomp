#include "ctx.h"
#include "zako.h"

typedef struct SubA {
    s16 unk0;
    u16 y;                              // attach point y
} SubA;

extern void Effect_DrawGlow_8006AC50(void *, s32, s32);

void ZakoAI_Type42_DrawGlow_801404A4(Zako *z, s32 flag) {
    u16 pos[3];
    SubA *p;

    p = (SubA *)z->attach0;
    pos[0] = z->posX;
    pos[1] = p->y + 0xF0;
    pos[2] = z->posZ;
    Effect_DrawGlow_8006AC50(pos, 2, flag != 0);
}
