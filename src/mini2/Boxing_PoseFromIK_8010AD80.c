#include "ctx.h"

typedef struct {
    s16 m[3][3];
} M33;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u8 padA[0x4A];
    MATRIX mats[14];
    SVECTOR sv[17];
    MATRIX m29C;
    s16 m2BC[3][3];
    u8 pad2CE[0xD4];
    s16 unk3A2;
    u8 pad3A4[8];
    u8 *unk3AC;
} Obj;

extern void *memcpy(void *, const void *, unsigned int);
extern s32 D_800BCD20[2];
extern s16 D_8012CDC8_ikChain[];
extern s16 D_8012CDF4_targetIkChain[];
extern MATRIX D_8012CE14;
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void func_8011C9A8(MATRIX *, MATRIX *);
extern void func_8011CAB8(MATRIX *, SVECTOR *, VECTOR *);
extern void func_8011C638(VECTOR *, VECTOR *);
extern void func_8011C848(MATRIX *, VECTOR *, VECTOR *);
extern void Boxing_CrossNormalize_8010A51C(VECTOR *, VECTOR *, VECTOR *);
extern void func_8011C758(MATRIX *, MATRIX *);
extern s32 Boxing_Length3_801109D0(s32, s32, s32);
extern s32 Boxing_TriangleLeg_80111C1C(s32, s32);

void Boxing_PoseFromIK_8010AD80(Obj *obj) {
    MATRIX m;
    MATRIX m2;
    SVECTOR sv;
    VECTOR v;
    u8 unused[0x110];
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;
    s16 i;
    MATRIX *cur;
    MATRIX *dst;
    s16 *ofs;
    s16 *s;
    u16 code;
    SVECTOR *sp;
    s32 k;
    s32 len;
    s32 q;
    s16 flip;

    sv.vx = 0;
    sv.vy = obj->unk8;
    sv.vz = 0;
    func_8011CF98(&sv, &m);
    obj->mats[0] = m;
    m2 = m;
    func_8011CF98(&obj->sv[0], &m);
    func_8011C9A8(&obj->mats[0], &m);
    obj->m29C = m2;
    obj->m2BC[0][0] = m2.m[0][0];
    obj->m2BC[1][0] = m2.m[0][1];
    obj->m2BC[2][0] = m2.m[0][2];
    obj->m2BC[0][1] = m2.m[1][0];
    obj->m2BC[1][1] = m2.m[1][1];
    obj->m2BC[2][1] = m2.m[1][2];
    obj->m2BC[0][2] = m2.m[2][0];
    obj->m2BC[1][2] = m2.m[2][1];
    obj->m2BC[2][2] = m2.m[2][2];
    func_8011CAB8(&m2, &obj->sv[1], &v);
    obj->mats[0].t[0] = obj->unk2 + v.vx;
    obj->mats[0].t[1] = obj->unk4 + v.vy;
    obj->mats[0].t[2] = obj->unk6 + v.vz;
    func_8011C9A8(&m2, &D_8012CE14);
    if (obj->unk3A2 >= 0x14) {
        s = D_8012CDF4_targetIkChain;
    } else {
        s = D_8012CDC8_ikChain;
    }
    dst = &obj->mats[1];
    ofs = (s16 *)(obj->unk3AC + 0x10);
    for (i = 1; i < 0xE; dst++, ofs += 5, i++) {
        code = *s++;
        cur = &obj->mats[code & 0xFF];
        switch (code & 0xFF00) {
        case 0:
            func_8011CF98(&obj->sv[*s], &m);
            *dst = *cur;
            func_8011C9A8(dst, &m);
            sv.vx = -ofs[0];
            sv.vy = ofs[1];
            sv.vz = -ofs[2];
            func_8011CAB8(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            s++;
            break;
        case 0x100:
            sp = &obj->sv[*s];
            func_8011CF98(sp, &m);
            *dst = *cur;
            func_8011C9A8(dst, &m);
            sv = sp[1];
            sv.vx -= ofs[0];
            sv.vy += ofs[1];
            sv.vz -= ofs[2];
            func_8011CAB8(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            s++;
            break;
        case 0x600:
            sp = &obj->sv[*s];
            func_8011CF98(sp, &m);
            m.m[0][2] += sp[1].vx;
            m.m[1][2] += sp[1].vy;
            m.m[2][2] += sp[1].vz;
            func_8011C758(cur, dst);
            func_8011C9A8(dst, &m);
            sv.vx = (sp[1].vx >> 8) - ofs[0];
            sv.vy = ofs[1] + (sp[1].vy >> 8);
            sv.vz = (sp[1].vz >> 8) - ofs[2];
            func_8011CAB8(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            s++;
            break;
        case 0x200:
            sv.vx = -ofs[0];
            sv.vy = ofs[1];
            sv.vz = -ofs[2];
            func_8011CAB8(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            sp = &obj->sv[*s++];
            b.vx = -sp[0].vx - sp[1].vx;
            b.vy = -sp[0].vy - sp[1].vy;
            b.vz = -sp[0].vz - sp[1].vz;
            if (!(b.vx | b.vy | b.vz)) {
                b.vz = 1;
            }
            func_8011C638(&b, &b);
            func_8011C848(cur, &b, &b);
            c.vx = sp[1].vx - sp[0].vx;
            c.vy = sp[1].vy - sp[0].vy;
            c.vz = sp[1].vz - sp[0].vz;
            if (!(c.vx | c.vy | c.vz)) {
                c.vx = 1;
            }
            func_8011C638(&c, &c);
            func_8011C848(cur, &c, &c);
            Boxing_CrossNormalize_8010A51C(&a, &c, &b);
            dst->m[0][0] = c.vx;
            dst->m[1][0] = c.vy;
            dst->m[2][0] = c.vz;
            dst->m[0][1] = a.vx;
            dst->m[1][1] = a.vy;
            dst->m[2][1] = a.vz;
            dst->m[0][2] = b.vx;
            dst->m[1][2] = b.vy;
            dst->m[2][2] = b.vz;
            break;
        case 0x400:
        case 0x500:
            k = D_800BCD20[(code >> 8) & 1];
            sv.vx = -ofs[0];
            sv.vy = ofs[1];
            sv.vz = -ofs[2];
            func_8011CAB8(cur, &sv, &v);
            v.vx += cur->t[0];
            dst->t[0] = v.vx;
            v.vy += cur->t[1];
            dst->t[1] = v.vy;
            v.vz += cur->t[2];
            dst->t[2] = v.vz;
            sp = &obj->sv[*s++];
            func_8011CAB8(&m2, &sp[2], &a);
            if (code & 0x100) {
                if (v.vy + a.vy >= -7) {
                    a.vy = -8 - v.vy;
                }
                dst[4].t[0] = v.vx + a.vx;
                dst[4].t[1] = v.vy + a.vy;
                dst[4].t[2] = v.vz + a.vz;
            }
            func_8011CAB8(&m2, sp, &b);
            if (code & 0x100) {
                Boxing_CrossNormalize_8010A51C(&c, &b, &a);
            } else {
                Boxing_CrossNormalize_8010A51C(&c, &a, &b);
            }
            Boxing_CrossNormalize_8010A51C(&b, &c, &a);
            len = Boxing_Length3_801109D0(a.vx, a.vy, a.vz) >> 1;
            q = k < len ? k : len;
            q = Boxing_TriangleLeg_80111C1C(k, q);
            flip = code & 0x100;
            if (flip) {
                q = -q;
            }
            d.vx = (a.vx * 2048 + b.vx * q) >> 12;
            d.vy = (a.vy * 2048 + b.vy * q) >> 12;
            d.vz = (a.vz * 2048 + b.vz * q) >> 12;
            dst[2].t[0] = v.vx + d.vx;
            dst[2].t[1] = v.vy + d.vy;
            dst[2].t[2] = v.vz + d.vz;
            a.vx -= d.vx;
            a.vy -= d.vy;
            a.vz -= d.vz;
            if (!(a.vx | a.vy | a.vz)) {
                a.vz = 1;
            }
            func_8011C638(&a, &a);
            if (!(d.vx | d.vy | d.vz)) {
                d.vz = 1;
            }
            func_8011C638(&d, &d);
            len -= k;
            if (!flip && len > 0) {
                dst[2].t[0] += (a.vx * len) >> 12;
                dst[2].t[1] += (a.vy * len) >> 12;
                dst[2].t[2] += (a.vz * len) >> 12;
            }
            Boxing_CrossNormalize_8010A51C(&b, &c, &d);
            dst->m[0][0] = c.vx;
            dst->m[1][0] = c.vy;
            dst->m[2][0] = c.vz;
            dst->m[0][1] = b.vx;
            dst->m[1][1] = b.vy;
            dst->m[2][1] = b.vz;
            dst->m[0][2] = d.vx;
            dst->m[1][2] = d.vy;
            dst->m[2][2] = d.vz;
            Boxing_CrossNormalize_8010A51C(&b, &c, &a);
            dst[2].m[0][0] = c.vx;
            dst[2].m[1][0] = c.vy;
            dst[2].m[2][0] = c.vz;
            dst[2].m[0][1] = b.vx;
            dst[2].m[1][1] = b.vy;
            dst[2].m[2][1] = b.vz;
            dst[2].m[0][2] = a.vx;
            dst[2].m[1][2] = a.vy;
            dst[2].m[2][2] = a.vz;
            if (code & 0x100) {
                memcpy(&dst[4], &dst[2], 18);
                func_8011CF98(&sp[4], &m);
                func_8011C9A8(&dst[4], &m);
            }
            break;
        }
    }
}
