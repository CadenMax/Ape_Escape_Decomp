#include "ctx.h"

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x302];
    SVECTOR unk30C;
    u8 pad314[0x514];
} Ent;

extern SVECTOR D_800BCE3C;
extern u16 D_800BCE04;
extern MATRIX D_801360E0[];
extern MATRIX D_80147450[];
extern Ent D_80146380[];
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *);

void Boxing_CameraFight_8010BE34(void) {
    Ent *e;
    MATRIX *m;
    MATRIX *m2;
    MATRIX *m0;
    SVECTOR v;
    SVECTOR a;
    SVECTOR r;
    u16 f;
    s16 i;
    s16 k;
    s16 cnt;
    s16 dz;
    s16 rx;

    f = D_800BCE04;
    e = D_80146380;
    if (f & 0x20) {
        if ((f & 0x10C0) == 0x10C0) {
            cnt = 2;
            k = 0;
            dz = 0x1388;
            rx = 0x300;
            D_800BCE04 = f | 0x2000;
        } else {
            cnt = 1;
            dz = 0xED8;
            rx = 0x380;
            k = f & 0x40;
            k = k == 0;
            D_800BCE04 = f & ~0x2000;
        }
        for (i = 0; i < cnt; i++, k++) {
            if (i == 0) {
                m = D_801360E0;
            } else {
                m = D_80147450;
            }
            e = &D_80146380[k];
            D_800BCE3C.vx = rx;
            D_800BCE3C.vy = 0;
            D_800BCE3C.vz = 0;
            func_8011CF98(&D_800BCE3C, m);
            func_8011CB08(m, &e->unk30C, &v);
            m->t[0] = -v.vx;
            m->t[1] = -v.vy;
            m->t[2] = dz - v.vz;
        }
    } else {
        m0 = D_801360E0;
        D_800BCE3C.vx = 0x240;
        D_800BCE3C.vy = -e->unk8;
        D_800BCE3C.vz = 0;
        m0->t[1] = 0x46;
        m0->t[0] = 0;
        m0->t[2] = 0xFA0;
        func_8011CF98(&D_800BCE3C, m0);
        m2 = D_80147450;
        *m2 = *m0;
        a.vx = (e[0].unk2 + e[1].unk2) / 2;
        a.vy = (e[0].unk4 + e[1].unk4) / 2;
        a.vz = (e[0].unk6 + e[1].unk6) / 2;
        func_8011CB08(m0, &a, &a);
        m0->t[0] -= a.vx;
        m0->t[1] -= a.vy;
        m0->t[2] -= a.vz;
        if (D_800BCE04 & 0x1000) {
            r = D_800BCE3C;
            r.vy -= e[1].unk8 - e[0].unk8;
            func_8011CF98(&r, m2);
            r.vx = (e[0].unk2 + e[1].unk2) / 2;
            r.vy = (e[0].unk4 + e[1].unk4) / 2;
            r.vz = (e[0].unk6 + e[1].unk6) / 2;
            func_8011CB08(m2, &r, &r);
            m2->t[0] -= r.vx;
            m2->t[1] -= r.vy;
            m2->t[2] -= r.vz;
            m0->t[2] += 600;
            m2->t[2] += 600;
        }
    }
}
