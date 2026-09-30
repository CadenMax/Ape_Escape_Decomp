#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Cfg;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[0x820];
} Ent;

extern s16 D_800BCE3C_camRot;
extern s16 D_800BCE3E_camRotY;
/* the rotation z is written through a struct lvalue: as a plain scalar the store
 * no longer orders before the gp loads (GCC 2.8.1 MEM_IN_STRUCT alias rule) */
typedef struct { s16 v; } RotZ;
extern RotZ D_800BCE40_camRotZ;
extern s16 D_800BCEE2_orbitYawStep;
extern s16 D_800BCEE4_orbitPitch;
extern s16 D_800BCEE6_orbitYawBase;
extern Cfg D_801360E0_camMatrix[];
extern Cfg D_80147450_camMatrix2[];
extern Ent D_80146380_boxers[];
extern void func_8011CF98(s16 *, Cfg *);
extern void func_8011CB08(Cfg *, SVECTOR *, SVECTOR *);

void Boxing_CameraOrbit_8010BC14(void) {
    Cfg *m;
    SVECTOR v;

    m = D_801360E0_camMatrix;
    D_800BCE40_camRotZ.v = 0;
    m->unk18 = 0x6C;
    m->unk1C = 0x1130;
    m->unk14 = 0;
    D_800BCEE2_orbitYawStep += 3;
    D_800BCE3C_camRot = D_800BCEE4_orbitPitch;
    D_800BCE3E_camRotY = D_800BCEE6_orbitYawBase + D_800BCEE2_orbitYawStep;
    func_8011CF98(&D_800BCE3C_camRot, m);
    D_80147450_camMatrix2[0] = *m;
    v.vy = 0;
    v.vx = (D_80146380_boxers[0].unk2 + D_80146380_boxers[1].unk2) / 2;
    v.vz = (D_80146380_boxers[0].unk6 + D_80146380_boxers[1].unk6) / 2;
    func_8011CB08(m, &v, &v);
    m->unk14 -= v.vx;
    m->unk18 -= v.vy;
    m->unk1C -= v.vz;
}
