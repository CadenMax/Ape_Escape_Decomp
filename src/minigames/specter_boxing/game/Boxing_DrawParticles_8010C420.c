#include "ctx.h"
#include "boxing.h"
#include "boxing.h"
#include "libgte.h"

void Boxing_DrawParticles_8010C420(s32 unused) {
    s16 f;
    s16 i;
    u32 *p;
    BoxingParticle *e;

    f = D_80135D08_gameFlags & BOXING_GAME_VS_MODE;
    SetGeomScreen(0x800);
    SetGeomOffset(0xA0, 0x80);
    SetRotMatrix(&D_801360E0_camMatrix);
    SetTransMatrix(&D_801360E0_camMatrix);
    e = D_80168970_particles;
    p = D_80135D90_curOt + 0x3FF;

    for (i = 0; i < 8; i++) {
        if (e->life) {
            Boxing_DrawParticle_8010C1C8(e, p, f);
        }

        e++;
    }

    if (f) {
        SetRotMatrix(&D_80147450_camMatrix2);
        SetTransMatrix(&D_80147450_camMatrix2);
        e = D_80168970_particles;
        p = D_80135D94_curOt2 + 0x3FF;

        for (i = 0; i < 8; i++) {
            if (e->life) {
                Boxing_DrawParticle_8010C1C8(e, p, f);
            }

            e++;
        }
    }
}
