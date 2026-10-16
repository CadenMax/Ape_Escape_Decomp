#include "ctx.h"
#include "zako.h"

typedef struct Unk801401E8 {
    s16 x;                              // attach point x
    s16 y;                              // attach point y
    s16 z;                              // attach point z
} Unk801401E8;

extern void Effect_DrawGlow_8006AC50(SVECTOR *, s32, s32);

void ZakoAI_Type30_AttachEffect_801401E8(Zako *z) {
    SVECTOR pos;
    Unk801401E8 *attach;

    attach = (Unk801401E8 *)z->attach0;
    pos.vx = attach->x;
    pos.vy = attach->y + 0xDC;
    pos.vz = attach->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 0);
}
