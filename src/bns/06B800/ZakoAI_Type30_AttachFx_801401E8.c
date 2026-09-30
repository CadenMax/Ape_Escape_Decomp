#include "ctx.h"
#include "zako.h"

typedef struct Unk801401E8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk801401E8;

extern void Effect_DrawGlow_8006AC50(SVECTOR *, s32, s32);

void ZakoAI_Type30_AttachFx_801401E8(Zako *arg0) {
    SVECTOR sp10;
    Unk801401E8 *p;

    p = (Unk801401E8 *)arg0->attach0;
    sp10.vx = p->unk0;
    sp10.vy = p->unk2 + 0xDC;
    sp10.vz = p->unk4;
    Effect_DrawGlow_8006AC50(&sp10, 2, 0);
}
