#include "ctx.h"
#include "boxing.h"
#include "boxing.h"

extern u16 D_80135D08_gameFlags;
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern BoxingParticle D_80168970_particles[];
extern MATRIX D_801360E0_camMatrix;
extern MATRIX D_80147450_camMatrix2;
extern void SetGeomScreen(s32);
extern void SetGeomOffset(s32, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Boxing_DrawParticle_8010C1C8(BoxingParticle *, u32 *, s16);

void Boxing_DrawParticles_8010C420(s32 unused) {
    s16 f;
    s16 i;
    u32 *p;
    BoxingParticle *e;

    f = D_80135D08_gameFlags & 0x1000;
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
