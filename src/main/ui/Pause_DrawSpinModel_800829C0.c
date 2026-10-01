#include "ctx.h"
#include "game.h"

//  OFX/OFY (control regs 24/25) written from general registers already shifted
// by the caller -- local, gte_extra.h style
#define gte_ldOFXY( r0, r1 ) __asm__ volatile ( \
        "ctc2   %0, $24;"                        \
        "ctc2   %1, $25"                         \
        :                                        \
        : "r"( r0 ), "r"( r1 ) )

#define gte_ldOFX(r0) __asm__ volatile ("ctc2 %0, $24" : : "r"(r0))
#define gte_ldOFY(r0) __asm__ volatile ("ctc2 %0, $25" : : "r"(r0))

extern Game D_800EC410_game;
extern SVECTOR D_800E7DC0_projVerts;
extern s32 D_800F4DC0_itemModel13;
extern s32 D_800AF180_aspectMatrix;

extern void Matrix_Identity_8004639C(MATRIX *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(void *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, void *);
extern void Model_EnvMapUVsRigid_80016D80(void *);
extern void Model_DrawEnvMap_8001CE74(s32, void *, void *);

void Pause_DrawSpinModel_800829C0(s32 x, s32 y) {
    SVECTOR *r;
    s32 *mdl;
    MATRIX m;

    r = &D_800E7DC0_projVerts;
    mdl = &D_800F4DC0_itemModel13;

    gte_ldOFXY(x << 16, y << 16);
    Matrix_Identity_8004639C(&m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0x800;
    r->vx = -func_8002FB70(D_800EC410_game.frame << 6) >> 4;
    r->vy = -func_8002FC40(D_800EC410_game.frame << 6) >> 4;
    r->vz = 0;
    func_8002FCE0(r, &m);
    func_8002FF70(&D_800AF180_aspectMatrix, &m, &m);
    Model_ProjectRigid_800161E0(mdl, &m, r);
    Model_EnvMapUVsRigid_80016D80(mdl);
    *(u8 *)0x1F8003F4 = 2;
    Model_DrawEnvMap_8001CE74((s32)D_800EC410_game.ot, r, mdl);
    { s32 a = 0xC00000; s32 b = 0x800000; gte_ldOFX(a); gte_ldOFY(b); }
}
