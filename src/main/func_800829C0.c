#include "ctx.h"

/* OFX/OFY (control regs 24/25) written from general registers already shifted
 * by the caller -- local, gte_extra.h style */
#define gte_ldOFXY( r0, r1 ) __asm__ volatile ( \
        "ctc2   %0, $24;"                        \
        "ctc2   %1, $25"                         \
        :                                        \
        : "r"( r0 ), "r"( r1 ) )

#define gte_ldOFX(r0) __asm__ volatile ("ctc2 %0, $24" : : "r"(r0))
#define gte_ldOFY(r0) __asm__ volatile ("ctc2 %0, $25" : : "r"(r0))

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} GameState;

extern GameState D_800EC410;
extern SVECTOR D_800E7DC0;
extern s32 D_800F4DC0;
extern s32 D_800AF180;

extern void Matrix_Identity_8004639C(MATRIX *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(void *, MATRIX *, MATRIX *);
extern void func_800161E0(void *, MATRIX *, void *);
extern void func_80016D80(void *);
extern void func_8001CE74(s32, void *, void *);

void func_800829C0(s32 x, s32 y) {
    SVECTOR *r;
    s32 *mdl;
    MATRIX m;

    r = &D_800E7DC0;
    mdl = &D_800F4DC0;

    gte_ldOFXY(x << 16, y << 16);
    Matrix_Identity_8004639C(&m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0x800;
    r->vx = -func_8002FB70(D_800EC410.unk0 << 6) >> 4;
    r->vy = -func_8002FC40(D_800EC410.unk0 << 6) >> 4;
    r->vz = 0;
    func_8002FCE0(r, &m);
    func_8002FF70(&D_800AF180, &m, &m);
    func_800161E0(mdl, &m, r);
    func_80016D80(mdl);
    *(u8 *)0x1F8003F4 = 2;
    func_8001CE74(D_800EC410.unk8, r, mdl);
    { s32 a = 0xC00000; s32 b = 0x800000; gte_ldOFX(a); gte_ldOFY(b); }
}
