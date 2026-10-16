#include "ctx.h"
#include "zako.h"

typedef struct Pos3 {
    s16 x;
    s16 y;
    s16 z;
} Pos3;

extern void Effect_DrawGlow_8006AC50(Pos3 *, s32, s32);

void ZakoAI_Type10_AttachEffect_801401DC(Zako *z) {
    Pos3 pos;
    Pos3 *attach;

    attach = (Pos3 *)z->attach0;
    pos.x = attach->x;
    pos.y = attach->y + 0xDC;
    pos.z = attach->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 1);
}
