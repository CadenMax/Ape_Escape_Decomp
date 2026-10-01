#include "ctx.h"
#include "zako.h"

typedef struct Unk801401E8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk801401E8;

extern void Effect_DrawGlow_8006AC50(SVECTOR *, s32, s32);

void ZakoAI_Type30_AttachFx_801401E8(Zako *z) {
    SVECTOR pos;
    Unk801401E8 *attach;

    attach = (Unk801401E8 *)z->attach0;
    pos.vx = attach->unk0;
    pos.vy = attach->unk2 + 0xDC;
    pos.vz = attach->unk4;
    Effect_DrawGlow_8006AC50(&pos, 2, 0);
}
