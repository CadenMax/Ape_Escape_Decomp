#include "ctx.h"
#include "gte_extra.h"

/* rtps with the previous vertex's SZ3 (+ bias) clamped into 0..0xFFC and
 * stored as a u16 -- the clamp is hand-written with $t4/$t5 scratch
 * (same block as MINI2 Boxing_DrawModel_80104818; "ri" so a constant bias assembles
 * as addi) */

/* rtps with no hazard nops that GNU as must not swap into the next branch's
 * delay slot (the original assembler never did) -- local */


typedef struct {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    s32 unk8;
} Mdl;

typedef struct {
    u32 tag;
    u32 c0;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} PolyFT4;

typedef struct {
    u8 pad0[0x14];
    SVECTOR t;
    u8 pad1C[4];
} Part;

typedef struct {
    u8 pad0[0x54];
    Part parts[1];
} ObjParts;

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
    u8 pad50[0x208 - 0x50];
    s32 unk208;
    s32 unk20C;
    s32 unk210;
    u8 pad214[0x2DC - 0x214];
    s16 unk2DC;
    s16 pad2DE;
    s16 unk2E0;
    s16 pad2E2;
    u8 pad2E4[0x314 - 0x2E4];
    struct {
        s16 x;
        s16 pad;
        s16 z;
        s16 pad2;
    } pos[2];
    u8 pad324[0x328 - 0x324];
    s16 unk328;
    u8 pad32A[0x36E - 0x32A];
    u16 unk36E;
    u8 pad370[0x3A2 - 0x370];
    s16 unk3A2;
    Mdl *mdl[2];
    u16 *unk3AC;
    u8 pad3B0[0x3BC - 0x3B0];
    s16 unk3BC;
    s16 pad3BE;
    PolyFT4 p3C0[2][8];
    u8 prims640[2][4][0xC];
    u8 prims6A0[2][2][0x28];
    u8 prims740[2][2][0xC];
} Obj;

extern s32 *D_800BCE20_boneData;
extern s16 D_800BCE94_bufIdx;
extern u16 D_8012E354_sinTable[];

extern void func_8011CD18(s32);
extern void func_8011CCF8(s32, s32);
extern void func_8011CCA8(void *);
extern void func_8011CCD8(void *);
extern void func_8011C9A8(MATRIX *, void *);
extern void func_8011C848(MATRIX *, SVECTOR *, VECTOR *);
extern s32 func_8011CF38(SVECTOR *, s32 *, s32 *, s32 *);
extern void func_8011C3C8(s32, void *);
extern void Boxing_DrawModelPrims_80100CC0(Mdl *, s32 *, s16 *, s32);

void Boxing_DrawBoxer_80101620(Obj *o, s16 idx, MATRIX *mat, s32 otz, u16 arg4, u16 arg5) {
    s32 buf[0x200];
    MATRIX m;
    s32 pr[2];
    DVECTOR sxy;
    SVECTOR sv;
    SVECTOR v;
    s32 z;
    s16 which;
    u8 *alt;
    Mdl *mdl;
    s16 cnt;
    s16 flag;
    s32 *out;
    s16 *zp;
    u16 *pc;
    SVECTOR *vp;
    SVECTOR *vb;
    s32 i;
    s32 n;
    s32 off;
    s32 c;
    s32 r;
    s16 d;
    s16 dz;
    s32 ot;
    s32 ot1;
    u8 *p;
    u8 *q;
    s16 x, y;
    s16 tx;

    which = arg4;
    if (o->unk3BC == 0) {
        arg5 = 0;
    }
    alt = (u8 *)D_800BCE20_boneData + D_800BCE20_boneData[o->unk3BC - 1] + 4;
    pc = o->unk3AC;
    mdl = o->mdl[idx];
    cnt = *pc;
    func_8011CD18(0x800);
    out = buf - 1;
    zp = (s16 *)0x1F7FFFFE;
    func_8011CCF8(0xA0, 0x80);
    pc++;
    vb = (SVECTOR *)((u8 *)mdl + mdl->unk8);
    flag = arg5;
    {
        for (i = 0; i < cnt; i++) {
            Part *pt = &((ObjParts *)o)->parts[i];
            m = *mat;
            func_8011C9A8(&m, pt);
            func_8011C848(mat, &pt->t, (VECTOR *)m.t);
            m.t[0] += mat->t[0];
            m.t[1] += mat->t[1];
            m.t[2] += mat->t[2];
            func_8011CCA8(&m);
            func_8011CCD8(&m);
            n = *(s16 *)pc;
            pc += 5;
            vp = vb;
            if (i == 2 && flag != 0) {
                vp = (SVECTOR *)alt;
            }
            vb += n;
            gte_ldv0(vp);
            gte_rtps_nn();
            if (n != 0) {
                do {
                    vp++;
                    out++;
                    zp++;
                    n--;
                    gte_ldv0(vp);
                    gte_stsxy(out);
                    gte_rtps_zst(zp, -0x800);
                } while (n != 0);
            }
        }
    }
    Boxing_DrawModelPrims_80100CC0(mdl, buf, (s16 *)0x1F800000, otz + 0xFFC);
    if (o->unk3A2 < 0x14 && (o->unk328 != 0 || o->unk4C < 0x1800)) {
        c = ((s16)D_8012E354_sinTable[(o->unk36E >> 2) & 0x3FF] >> 4) + 0x40;
        c = c | (c << 8) | (c << 16);
        q = o->prims6A0[D_800BCE94_bufIdx][which];
        func_8011CCA8(mat);
        func_8011CCD8(mat);
        sv.vx = o->unk208;
        sv.vy = o->unk20C;
        sv.vz = o->unk210;
        r = func_8011CF38(&sv, (s32 *)&sxy, &pr[0], &pr[0]);
        d = r;
        if ((s16)r < 0x200) {
            d = 0x200;
        }
        d = 0x7000 / (s16)d;
        ((PolyFT4 *)q)->c0 = c | 0x2E000000;
        ((PolyFT4 *)q)->x0 = ((PolyFT4 *)q)->x2 = sxy.vx - d;
        ((PolyFT4 *)q)->x1 = ((PolyFT4 *)q)->x3 = sxy.vx + d;
        ((PolyFT4 *)q)->y0 = ((PolyFT4 *)q)->y1 = sxy.vy - d;
        ((PolyFT4 *)q)->y2 = ((PolyFT4 *)q)->y3 = sxy.vy + d;
        dz = r - 0x210;
        if (dz < 0) {
            dz = 0;
        }
        if (dz >= 0x400) {
            dz = 0x3FF;
        }
        ot1 = dz;
        ot1 *= 4;
        ot1 -= 0xFFC;
        ot1 = otz - ot1;
        func_8011C3C8(ot1, o->prims740[D_800BCE94_bufIdx][which]);
        func_8011C3C8(ot1, q);
    }
    func_8011CCA8(mat);
    func_8011CCD8(mat);
    for (i = (o->unk3A2 >= 0x14); i < 2; i++) {
        v.vy = 0;
        v.vx = x = o->pos[i].x;
        v.vz = y = o->pos[i].z;
        gte_ldv0(&v);
        p = (u8 *)&o->p3C0[D_800BCE94_bufIdx][which * 4 + i * 2];
        gte_rtps_b();
        tx = x - 0x60;
        v.vx = tx - ((x - o->unk2DC) >> 1);
        tx = y - 0x70;
        v.vz = tx - ((y - o->unk2E0) >> 1);
        gte_stsxy(p + 0x10);
        gte_stsxy(p + 0x38);
        gte_stsz(&z);
        gte_ldv0(&v);
        z = (z - 0x7D0) >> 2;
        gte_rtps_nr();
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x400) {
            z = 0x3FF;
        }
        v.vx += 0xC0;
        gte_stsxy(p + 8);
        gte_stsxy(p + 0x30);
        gte_ldv0(&v);
        gte_rtps();
        v.vx -= 0xC0;
        v.vz += 0xE0;
        gte_stsxy(p + 0x18);
        gte_ldv0(&v);
        gte_rtps();
        v.vx += 0xC0;
        gte_stsxy(p + 0x40);
        gte_ldv0(&v);
        gte_rtps();
        ot = z * 4;
        ot -= 0xFFC;
        ot = otz - ot;
        func_8011C3C8(ot, o->prims640[D_800BCE94_bufIdx][which * 2 + i]);
        gte_stsxy(p + 0x20);
        gte_stsxy(p + 0x48);
        func_8011C3C8(ot, p);
        func_8011C3C8(ot, p + 0x28);
    }
}
