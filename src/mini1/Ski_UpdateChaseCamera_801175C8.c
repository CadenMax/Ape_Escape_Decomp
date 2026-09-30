#include "ctx.h"

typedef struct {
    s32 x;
    s32 z;
    s32 y;
    u8 padC[0xC];
    s32 unk18;
    u8 pad1C[8];
    s16 unk24;
    s16 unk26;
    u8 pad28[0x58];
} Obj;

extern Obj D_80141E30[];
extern s16 D_80179D58[];
extern s16 D_8013906C[];
extern u16 D_800BCE70;
extern u16 D_800BCE78;
extern u16 D_800BCEC0;
extern s16 D_800BCF54[2];
extern s32 D_800BCE30[2];
extern s32 D_800BCF10[2];
extern s16 D_800BCE66;
extern s32 D_800BCE90;
extern s32 D_800BCE94;
extern s32 D_800BCE20;
extern s32 D_800BCE24;
extern s32 D_800BCE28;
extern MATRIX D_80142C08;
extern MATRIX D_80144E40;
extern s32 Ski_Atan2_8011DD7C(s32, s32);
extern void func_80128CD8(SVECTOR *, MATRIX *);
extern void func_801287C8(MATRIX *, SVECTOR *, VECTOR *);
extern void func_80128878(MATRIX *, VECTOR *);
extern void func_80128528(MATRIX *, VECTOR *, VECTOR *);
extern s32 Ski_GetTerrainHeight_80117324(s16, s16);

void Ski_UpdateChaseCamera_801175C8(s16 flag, s16 id) {
    SVECTOR r;
    VECTOR v;
    VECTOR w;
    VECTOR unused;
    SVECTOR a;
    SVECTOR unused2;
    SVECTOR *pa;
    Obj *p;
    s16 tf;
    s16 k;
    s32 mm;
    s32 px, py, pz;
    s32 ang, cur, d, m;
    s32 cur2, d2;
    s32 t, tgt, s;
    s32 tx;

    p = &D_80141E30[D_80179D58[id]];
    pa = &a;
    pa->vz = D_8013906C[(p->unk18 >> 8) & 0x3FF];
    pa->pad = D_8013906C[((p->unk18 >> 8) + 0x100) & 0x3FF];
    tf = 0;
    if (id == 0) {
        mm = D_800BCE70;
        mm &= 0xC;
    } else {
        mm = D_800BCE78;
        mm &= 0xC;
    }
    k = 0;
    if (mm == 0xC) {
        if (D_800BCEC0 & 0x40) {
            pa = &a;
            tx = p->x;
            pa->vy = p->z >> 10;
            pa->vz = D_8013906C[(p->unk18 >> 8) & 0x3FF];
            tf = 1;
            { s16 pd = D_8013906C[((p->unk18 >> 8) + 0x100) & 0x3FF];
            a.vx = (tx >> 10) + 0x400;
            pa->pad = pd; }
        }
        k = 1;
    }
    if (D_800BCF54[id] != k) {
        D_800BCF54[id] = k;
        D_800BCE30[id] = 0x3000;
        D_800BCF10[id] = (0x800 - (s16)Ski_Atan2_8011DD7C(pa->vz, pa->pad)) << 6;
    }
    D_800BCE66 = 0x1E0;
    D_800BCE90 = 0x40;
    D_800BCE94 = 0x300;
    px = p->x;
    py = p->y << 2;
    pz = p->z;
    if (flag) {
        ang = p->unk18 - ((p->unk24 + p->unk26) << 6);
        cur = D_800BCF10[id];
        d = ang - cur;
        m = d & 0x3FFFF;
        if (m & 0x20000) {
            m = -m & 0x3FFFF;
        }
        m >>= 4;
        if (m < 0x10) {
            m = 0x10;
        }
        if (m >= 0x4000) {
            m = 0x4000;
        }
        if (d & 0x20000) {
            D_800BCF10[id] = cur - m;
            if (!((ang - D_800BCF10[id]) & 0x20000)) {
                D_800BCF10[id] = ang;
            }
        } else {
            D_800BCF10[id] = cur + m;
            if ((ang - D_800BCF10[id]) & 0x20000) {
                D_800BCF10[id] = ang;
            }
        }
        r.vx = D_800BCE30[id] >> 8;
        r.vy = (D_800BCF10[id] >> 6) & 0xFFF;
        r.vz = 0;
        if (tf) {
            r.vy ^= 0x800;
        }
        func_80128CD8(&r, &D_80142C08);
        r.vx = 0;
        r.vy = 0;
        r.vz = D_800BCE94;
        func_801287C8(&D_80142C08, &r, &v);
        { s32 q = py - 0x400; t = q - Ski_GetTerrainHeight_80117324((px >> 10) - v.vx, (pz >> 10) - v.vz); }
        if (t < 0) {
            t = 0;
        }
        if (t > 0x3FFFF) {
            t = 0x40000;
        }
        t = (t >> 2) + 0x2200;
        cur2 = D_800BCE30[id];
        d2 = t - cur2;
        if (d2 >= 0) {
            D_800BCE30[id] = cur2 + (0x20 + (d2 >> 3));
            if (t - D_800BCE30[id] < 0) {
                D_800BCE30[id] = t;
            }
        } else {
            D_800BCE30[id] = cur2 + (-0x10 + (d2 >> 4));
            if (t - D_800BCE30[id] >= 0) {
                D_800BCE30[id] = t;
            }
        }
    }

    r.vx = D_800BCE30[id] >> 8;
    r.vy = -(D_800BCF10[id] >> 6);
    r.vz = 0;
    if (tf) {
        r.vy ^= 0x800;
    }
    func_80128CD8(&r, &D_80142C08);
    w.vx = 0x2400;
    w.vz = 0x2000;
    w.vy = 0x2400;
    func_80128878(&D_80142C08, &w);
    v.vx = px;
    v.vy = py;
    v.vz = pz;
    func_80128528(&D_80142C08, &v, &w);
    D_80142C08.t[0] = -w.vx / 1024;
    D_80142C08.t[1] = -w.vy / 1024 + D_800BCE90 * 2;
    D_80142C08.t[2] = -w.vz / 1024 + D_800BCE94 * 2;
    D_80144E40.t[0] = -w.vx / 512;
    D_80144E40.t[1] = -w.vy / 512 + D_800BCE90 * 4;
    D_80144E40.t[2] = -w.vz / 512 + D_800BCE94 * 4;
    s = D_800BCE66 + (0xC00 - D_800BCE94);
    D_800BCE20 = px + D_80142C08.m[2][0] * s / 8;
    D_800BCE24 = py + D_80142C08.m[2][1] * s / 8;
    D_800BCE28 = pz + D_80142C08.m[2][2] * s / 8;
}
