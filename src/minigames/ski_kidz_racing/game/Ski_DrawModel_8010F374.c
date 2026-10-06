#include "ctx.h"

typedef struct E8 {
    s16 pad;
    s16 x;
    s16 y;
    s16 z;
} E8;

typedef struct {
    s32 sxy;
    s16 z;
    s16 pad;
} Scr;

typedef struct {
    u32 tag;
    u32 rgbc;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} PF3;

typedef struct {
    u32 tag;
    u32 rgbc;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} PF4;

typedef struct {
    u32 tag;
    u32 rgbc;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad2;
} PFT3;

typedef struct {
    u32 tag;
    u32 rgbc;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} PFT4;

typedef struct {
    u32 tag;
    u32 rgbc;
    s32 xy0;
    s32 xy1;
} PL2;

#define SCR ((Scr *)0x1F800000)
#define ABS(x) ((x) < 0 ? -(x) : (x))

extern E8 *D_8016F7B0_modelBones[6];
extern s16 *D_8016F798_modelHeaders[6];
extern s32 D_80173A88_modelBoneOrigins[6][32];
extern MATRIX D_80142C08_viewMatrix;
extern MATRIX D_80144E40_modelViewTrans;
extern u16 D_80138658_modelBoneLists[];
extern s16 D_800BCE66_geomScreen;
extern s32 D_800BCE94_camDist;
extern s32 D_800BCF30_modelViewX;
extern s32 D_800BCF34_modelViewZ;
extern s16 D_800BCF28_modelPrimWords;
extern u8 *D_800BCF2C_modelPrimCursor;

extern void func_80128CD8(SVECTOR *, MATRIX *);
extern void func_80128878(MATRIX *, VECTOR *);
extern void func_801286B8(MATRIX *, MATRIX *);
extern void func_80128528(MATRIX *, VECTOR *, VECTOR *);
extern void func_801289B8(MATRIX *);
extern void func_801289E8(MATRIX *);
extern s32 func_80128CA8(s32, s32, s32);
extern s32 func_80128B38(s32, s32, s32);
extern void func_80127F58(u32 *, void *);

s16 Ski_DrawModel_8010F374(s16 n, s32 x, s32 y, s32 z, s32 ry, SVECTOR *pose, u32 *ot) {
    VECTOR v10;
    VECTOR v20;
    SVECTOR sv;
    MATRIX mats[8];
    MATRIX m138;
    MATRIX m158;
    s32 pad[2];
    s32 sz;
    s16 i;
    s16 ret;
    s16 nv;
    s16 nf;
    s16 *hdr;
    E8 *bones;
    s32 *tab;
    s16 h;
    s16 cnt;
    u16 v;
    u16 w;
    s16 k;
    u16 *p;
    VECTOR *vec;
    MATRIX *m;
    s32 t0;
    s32 t1;
    s32 t2;
    s16 s;
    s32 zc;
    Scr *sc;
    s16 end;
    s16 *fl;
    u8 *prim;
    s16 code;
    Scr *s1;
    Scr *s2;
    Scr *s3;
    u32 c0;
    u32 c1;
    u16 *uva;
    u16 *uvb;
    u16 tp;
    s16 cl;
    s16 clad;
    s16 key;

    hdr = D_8016F798_modelHeaders[n];
    bones = D_8016F7B0_modelBones[n];
    tab = D_80173A88_modelBoneOrigins[n];
    h = (pose[8].vy + pose[9].vy) / 2;
    sv.vx = 0;
    sv.vy = ry;
    sv.vz = 0;
    func_80128CD8(&sv, &m138);
    m158 = D_80142C08_viewMatrix;
    v20.vx = v20.vy = v20.vz = 0x800;
    func_80128878(&m158, &v20);
    func_801286B8(&m158, &m138);
    func_80128CD8(pose, &m138);
    mats[0] = m158;
    func_801286B8(&mats[0], &m138);
    v20.vx = x * 2;
    v20.vy = (y - (h << 8)) * 2;
    v20.vz = z * 2;
    func_80128528(&D_80142C08_viewMatrix, &v20, &v20);
    func_80128528(&m158, (VECTOR *)&tab[1], &v10);
    mats[0].t[0] = t0 = D_80144E40_modelViewTrans.t[0] + (v10.vx + v20.vx) / 1024;
    mats[0].t[1] = t1 = D_80144E40_modelViewTrans.t[1] + (v10.vy + v20.vy) / 1024;
    mats[0].t[2] = t2 = D_80144E40_modelViewTrans.t[2] + (v10.vz + v20.vz) / 1024;
    D_800BCF30_modelViewX = t0;
    D_800BCF34_modelViewZ = t2 - D_800BCE66_geomScreen * 2;
    if (t2 < D_800BCE66_geomScreen || (D_800BCE94_camDist + 0x1800) * 4 < t2 ||
        (s = t2 * 160 / D_800BCE66_geomScreen, ret = t2 >> 2, ABS(t0) - 0x20 > s) || s < ABS(t1) - 0x30) {
        return 0;
    }
    tab[25] = (bones[6].x + pose[8].vx) << 10;
    tab[26] = (bones[6].y + pose[8].vy) << 10;
    tab[27] = (bones[6].z + pose[8].vz) << 10;
    tab[29] = (bones[7].x + pose[9].vx) << 10;
    tab[30] = (bones[7].y + pose[9].vy) << 10;
    tab[31] = (bones[7].z + pose[9].vz) << 10;
    ((SVECTOR *)(hdr + 2))[42].vz = ((SVECTOR *)(hdr + 2))[43].vz = ((SVECTOR *)(hdr + 2))[40].vz + pose[10].vx;
    ((SVECTOR *)(hdr + 2))[52].vz = ((SVECTOR *)(hdr + 2))[53].vz = ((SVECTOR *)(hdr + 2))[50].vz + pose[10].vy;
    if (pose[10].vz < 0x80) {
        i = (0x80 - pose[10].vz) >> 2;
    } else {
        i = 0;
    }
    ((SVECTOR *)(hdr + 2))[42].vx = ((SVECTOR *)(hdr + 2))[40].vx - i;
    ((SVECTOR *)(hdr + 2))[43].vx = ((SVECTOR *)(hdr + 2))[41].vx + i;
    ((SVECTOR *)(hdr + 2))[52].vx = ((SVECTOR *)(hdr + 2))[50].vx + i;
    ((SVECTOR *)(hdr + 2))[53].vx = ((SVECTOR *)(hdr + 2))[51].vx - i;
    clad = (pose[10].vz >> 4) - 8;
    key = 0x7C20;
    p = D_80138658_modelBoneLists;
    m = mats;
    for (i = 0; i < 8; i++, m++) {
        cnt = *p++;
        while (cnt > 0) {
            w = *p++;
            k = w & 0x7FFF;
            vec = (VECTOR *)(&tab[k * 4] + 1);
            func_80128CD8(&pose[k], &m138);
            v = w & 0x8000;
            if (v) {
                mats[k] = m158;
                func_801286B8(&mats[k], &m138);
                func_80128528(&m158, vec, &v10);
                mats[k].t[0] = D_80144E40_modelViewTrans.t[0] + (v10.vx + v20.vx) / 1024;
                mats[k].t[1] = D_80144E40_modelViewTrans.t[1] + (v10.vy + v20.vy) / 1024;
                mats[k].t[2] = D_80144E40_modelViewTrans.t[2] + (v10.vz + v20.vz) / 1024;
            } else {
                mats[k] = *m;
                func_801286B8(&mats[k], &m138);
                func_80128528(&mats[i], vec, &v10);
                mats[k].t[0] = m->t[0] + v10.vx / 1024;
                mats[k].t[1] = m->t[1] + v10.vy / 1024;
                mats[k].t[2] = m->t[2] + v10.vz / 1024;
            }
            // do/while(0) around the decrement: swaps the s4/s5 allocation of cnt and m; needed for the byte match
            do { cnt--; } while (0);
        }
    }
    nf = hdr[1];
    nv = hdr[0];
    if (nv > 0x100) {
        return ret;
    }
    sc = SCR - 1;
    zc = mats[0].t[2];
    p = (u16 *)(hdr + 2);
    gte_ldv0(p);
    for (i = 0; i < 8; i++) {
        func_801289B8(&mats[i]);
        func_801289E8(&mats[i]);
        gte_rtps_b();
        end = bones[i + 1].pad;
        for (v = bones[i].pad; (s16)v < end; ) {
            p += 4;
            sc++;
            v++;
            gte_ldv0(p);
            gte_stsxy(&sc->sxy);
            gte_stsz(&sz);
            gte_rtps();
            sz = sz - zc + 0x40;
            if (sz < 0) {
                sc->z = 0;
            } else {
                sc->z = *(s16 *)&sz;
                if (sc->z >= 0x7E) {
                    sc->z = 0x7D;
                }
            }
        }
    }
    {
    u32 *ot2;
    prim = D_800BCF2C_modelPrimCursor;
    fl = (s16 *)((SVECTOR *)(hdr + 2) + nv);
    ot2 = ot + 62;
    for (i = 0; i < nf; i++) {
        code = *fl++;
        switch (code) {
        case 0x21:
            sc = &SCR[fl[0]];
            s1 = &SCR[fl[1]];
            s2 = &SCR[fl[2]];
            c0 = (u16)fl[3] | (fl[4] << 16);
            c1 = (u16)fl[5] | (fl[6] << 16);
            fl += 7;
            D_800BCF28_modelPrimWords += 5;
            if (D_800BCF28_modelPrimWords > 0x800) {
                break;
            }
            ((PF3 *)prim)->xy0 = sc->sxy;
            ((PF3 *)prim)->xy1 = s1->sxy;
            ((PF3 *)prim)->xy2 = s2->sxy;
            if (func_80128CA8(sc->sxy, s1->sxy, s2->sxy) >= 0) {
                ((PF3 *)prim)->rgbc = c0;
            } else {
                ((PF3 *)prim)->rgbc = c1;
            }
            prim[7] = 0x20;
            prim[3] = 4;
            func_80127F58(ot2 - ((sc->z * 2 + s1->z + s2->z) >> 3), prim);
            prim += sizeof(PF3);
            break;
        case 0x25:
            sc = &SCR[fl[0]];
            s1 = &SCR[fl[1]];
            s2 = &SCR[fl[2]];
            tp = fl[3];
            cl = fl[4];
            uva = (u16 *)&fl[5];
            uvb = (u16 *)&fl[8];
            fl += 11;
            D_800BCF28_modelPrimWords += 8;
            if (D_800BCF28_modelPrimWords > 0x800) {
                break;
            }
            ((PFT3 *)prim)->xy0 = sc->sxy;
            ((PFT3 *)prim)->xy1 = s1->sxy;
            ((PFT3 *)prim)->xy2 = s2->sxy;
            if (func_80128CA8(sc->sxy, s1->sxy, s2->sxy) >= 0) {
                ((PFT3 *)prim)->uv0 = uva[0];
                ((PFT3 *)prim)->uv1 = uva[1];
                ((PFT3 *)prim)->uv2 = uva[2];
            } else {
                ((PFT3 *)prim)->uv0 = uvb[0];
                ((PFT3 *)prim)->uv1 = uvb[1];
                ((PFT3 *)prim)->uv2 = uvb[2];
            }
            ((PFT3 *)prim)->tpage = tp;
            ((PFT3 *)prim)->clut = cl;
            prim[7] = 0x25;
            prim[3] = 7;
            func_80127F58(ot2 - func_80128B38(sc->z, s1->z, s2->z) * 2, prim);
            prim += sizeof(PFT3);
            break;
        case 0x29:
            sc = &SCR[fl[0]];
            s1 = &SCR[fl[1]];
            s2 = &SCR[fl[2]];
            s3 = &SCR[fl[3]];
            c0 = (u16)fl[4] | (fl[5] << 16);
            c1 = (u16)fl[6] | (fl[7] << 16);
            fl += 8;
            D_800BCF28_modelPrimWords += 6;
            if (D_800BCF28_modelPrimWords > 0x800) {
                break;
            }
            ((PF4 *)prim)->xy0 = sc->sxy;
            ((PF4 *)prim)->xy1 = s1->sxy;
            ((PF4 *)prim)->xy2 = s2->sxy;
            ((PF4 *)prim)->xy3 = s3->sxy;
            if (func_80128CA8(sc->sxy, s1->sxy, s2->sxy) >= 0) {
                ((PF4 *)prim)->rgbc = c0;
            } else {
                ((PF4 *)prim)->rgbc = c1;
            }
            prim[7] = 0x28;
            prim[3] = 5;
            func_80127F58(ot2 - ((sc->z + s1->z + s2->z + s3->z) >> 3), prim);
            prim += sizeof(PF4);
            break;
        case 0x2D:
        case 0x2F:
            sc = &SCR[fl[0]];
            tp = fl[4];
            s1 = &SCR[fl[1]];
            s2 = &SCR[fl[2]];
            s3 = &SCR[fl[3]];
            cl = fl[5];
            if (cl == key) {
                cl += clad;
            }
            uva = (u16 *)&fl[6];
            uvb = (u16 *)&fl[10];
            fl += 14;
            D_800BCF28_modelPrimWords += 10;
            if (D_800BCF28_modelPrimWords > 0x800) {
                break;
            }
            ((PFT4 *)prim)->xy0 = sc->sxy;
            ((PFT4 *)prim)->xy1 = s1->sxy;
            ((PFT4 *)prim)->xy2 = s2->sxy;
            ((PFT4 *)prim)->xy3 = s3->sxy;
            if (func_80128CA8(sc->sxy, s1->sxy, s2->sxy) >= 0) {
                ((PFT4 *)prim)->uv0 = uva[0];
                ((PFT4 *)prim)->uv1 = uva[1];
                ((PFT4 *)prim)->uv2 = uva[2];
                ((PFT4 *)prim)->uv3 = uva[3];
            } else {
                ((PFT4 *)prim)->uv0 = uvb[0];
                ((PFT4 *)prim)->uv1 = uvb[1];
                ((PFT4 *)prim)->uv2 = uvb[2];
                ((PFT4 *)prim)->uv3 = uvb[3];
            }
            ((PFT4 *)prim)->tpage = tp;
            ((PFT4 *)prim)->clut = cl;
            prim[7] = 0x2D;
            prim[3] = 9;
            func_80127F58(ot2 - ((sc->z + s1->z + s2->z + s3->z) >> 3), prim);
            prim += sizeof(PFT4);
            break;
        case 0x40:
            sc = &SCR[fl[0]];
            s1 = &SCR[fl[1]];
            c0 = (u16)fl[2] | (fl[3] << 16);
            fl += 4;
            D_800BCF28_modelPrimWords += 4;
            if (D_800BCF28_modelPrimWords > 0x800) {
                break;
            }
            ((PL2 *)prim)->xy0 = sc->sxy;
            ((PL2 *)prim)->xy1 = s1->sxy;
            ((PL2 *)prim)->rgbc = c0;
            prim[7] = 0x40;
            prim[3] = 3;
            func_80127F58(ot2 - ((sc->z + s1->z) >> 2), prim);
            prim += sizeof(PL2);
            break;
        }
    }
    }
    D_800BCF2C_modelPrimCursor = prim;
    return ret;
}
