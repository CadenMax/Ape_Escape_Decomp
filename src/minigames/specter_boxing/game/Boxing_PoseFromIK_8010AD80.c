#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// The skeleton data (Boxer.skeleton): a bone count, then one 10-byte record per bone. Boxing_DrawBoxer_80101620
// projects nverts vertices per bone; here ofs is the bone's offset from its parent (x and z negated).
typedef struct BoxerBoneRec {
    s16 nverts;
    s16 unk2;
    s16 ofs[3];
} BoxerBoneRec;

typedef struct BoxerSkeleton {
    u16 count;
    BoxerBoneRec bones[1];
} BoxerSkeleton;

typedef struct {
    s16 m[3][3];
} M33;

extern void *memcpy(void *, const void *, unsigned int);
extern s32 D_80135C24_ikBoneLengths[2];
extern s16 D_8012CDC8_ikChain[];
extern s16 D_8012CDF4_targetIkChain[];
extern MATRIX D_8012CE14_rotX90Matrix;
extern void RotMatrix(SVECTOR *, MATRIX *);
extern void MulMatrix(MATRIX *, MATRIX *);
extern void ApplyMatrix(MATRIX *, SVECTOR *, VECTOR *);
extern void VectorNormal(VECTOR *, VECTOR *);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void MatrixNormal(MATRIX *, MATRIX *);
extern s32 Boxing_Length3_801109D0(s32, s32, s32);
extern s32 Boxing_TriangleLeg_80111C1C(s32, s32);

void Boxing_PoseFromIK_8010AD80(Boxer *obj) {
    MATRIX m;
    MATRIX m2;
    SVECTOR sv;
    VECTOR v;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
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
    sv.vy = obj->facing;
    sv.vz = 0;
    RotMatrix(&sv, &m);
    obj->bones[0] = m;
    m2 = m;
    RotMatrix(&obj->pose[0], &m);
    MulMatrix(&obj->bones[0], &m);
    obj->bodyMat = m2;
    obj->bodyMatInv.m[0][0] = m2.m[0][0];
    obj->bodyMatInv.m[1][0] = m2.m[0][1];
    obj->bodyMatInv.m[2][0] = m2.m[0][2];
    obj->bodyMatInv.m[0][1] = m2.m[1][0];
    obj->bodyMatInv.m[1][1] = m2.m[1][1];
    obj->bodyMatInv.m[2][1] = m2.m[1][2];
    obj->bodyMatInv.m[0][2] = m2.m[2][0];
    obj->bodyMatInv.m[1][2] = m2.m[2][1];
    obj->bodyMatInv.m[2][2] = m2.m[2][2];
    ApplyMatrix(&m2, &obj->pose[1], &v);
    obj->bones[0].t[0] = obj->x + v.vx;
    obj->bones[0].t[1] = obj->y + v.vy;
    obj->bones[0].t[2] = obj->z + v.vz;
    MulMatrix(&m2, &D_8012CE14_rotX90Matrix);

    if (obj->id >= 0x14) {
        s = D_8012CDF4_targetIkChain;
    } else {
        s = D_8012CDC8_ikChain;
    }

    dst = &obj->bones[1];
    ofs = ((BoxerSkeleton *)obj->skeleton)->bones[1].ofs;
    // ofs += 5: one bone record; a BoxerBoneRec pointer stepped instead changes the code; needed for the byte match
    for (i = 1; i < 0xE; dst++, ofs += 5, i++) {
        code = *s++;
        cur = &obj->bones[code & 0xFF];

        switch (code & 0xFF00) {
        case 0:
            RotMatrix(&obj->pose[*s], &m);
            *dst = *cur;
            MulMatrix(dst, &m);
            sv.vx = -ofs[0];
            sv.vy = ofs[1];
            sv.vz = -ofs[2];
            ApplyMatrix(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            s++;
            break;
        case 0x100:
            sp = &obj->pose[*s];
            RotMatrix(sp, &m);
            *dst = *cur;
            MulMatrix(dst, &m);
            sv = sp[1];
            sv.vx -= ofs[0];
            sv.vy += ofs[1];
            sv.vz -= ofs[2];
            ApplyMatrix(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            s++;
            break;
        case 0x600:
            sp = &obj->pose[*s];
            RotMatrix(sp, &m);
            m.m[0][2] += sp[1].vx;
            m.m[1][2] += sp[1].vy;
            m.m[2][2] += sp[1].vz;
            MatrixNormal(cur, dst);
            MulMatrix(dst, &m);
            sv.vx = (sp[1].vx >> 8) - ofs[0];
            sv.vy = ofs[1] + (sp[1].vy >> 8);
            sv.vz = (sp[1].vz >> 8) - ofs[2];
            ApplyMatrix(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            s++;
            break;
        case 0x200:
            sv.vx = -ofs[0];
            sv.vy = ofs[1];
            sv.vz = -ofs[2];
            ApplyMatrix(cur, &sv, &v);
            dst->t[0] = cur->t[0] + v.vx;
            dst->t[1] = cur->t[1] + v.vy;
            dst->t[2] = cur->t[2] + v.vz;
            sp = &obj->pose[*s++];
            b.vx = -sp[0].vx - sp[1].vx;
            b.vy = -sp[0].vy - sp[1].vy;
            b.vz = -sp[0].vz - sp[1].vz;
            if (!(b.vx | b.vy | b.vz)) {
                b.vz = 1;
            }

            VectorNormal(&b, &b);
            ApplyMatrixLV(cur, &b, &b);
            c.vx = sp[1].vx - sp[0].vx;
            c.vy = sp[1].vy - sp[0].vy;
            c.vz = sp[1].vz - sp[0].vz;
            if (!(c.vx | c.vy | c.vz)) {
                c.vx = 1;
            }

            VectorNormal(&c, &c);
            ApplyMatrixLV(cur, &c, &c);
            // Called through a cast where the bytes need it: it passes 3 arguments to a function that takes 2.
            ((void (*)(VECTOR *, VECTOR *, VECTOR *))Boxing_CrossNormalize_8010A51C)(&a, &c, &b);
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
            k = D_80135C24_ikBoneLengths[(code >> 8) & 1];
            sv.vx = -ofs[0];
            sv.vy = ofs[1];
            sv.vz = -ofs[2];
            ApplyMatrix(cur, &sv, &v);
            v.vx += cur->t[0];
            dst->t[0] = v.vx;
            v.vy += cur->t[1];
            dst->t[1] = v.vy;
            v.vz += cur->t[2];
            dst->t[2] = v.vz;
            sp = &obj->pose[*s++];
            ApplyMatrix(&m2, &sp[2], &a);

            if (code & 0x100) {
                if (v.vy + a.vy >= -7) {
                    a.vy = -8 - v.vy;
                }

                dst[4].t[0] = v.vx + a.vx;
                dst[4].t[1] = v.vy + a.vy;
                dst[4].t[2] = v.vz + a.vz;
            }

            ApplyMatrix(&m2, sp, &b);

            if (code & 0x100) {
                // Called through a cast where the bytes need it: it passes 3 arguments to a function that takes 2.
                ((void (*)(VECTOR *, VECTOR *, VECTOR *))Boxing_CrossNormalize_8010A51C)(&c, &b, &a);
            } else {
                // Called through a cast where the bytes need it: it passes 3 arguments to a function that takes 2.
                ((void (*)(VECTOR *, VECTOR *, VECTOR *))Boxing_CrossNormalize_8010A51C)(&c, &a, &b);
            }

            // Called through a cast where the bytes need it: it passes 3 arguments to a function that takes 2.
            ((void (*)(VECTOR *, VECTOR *, VECTOR *))Boxing_CrossNormalize_8010A51C)(&b, &c, &a);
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

            VectorNormal(&a, &a);

            if (!(d.vx | d.vy | d.vz)) {
                d.vz = 1;
            }

            VectorNormal(&d, &d);
            len -= k;
            if (!flip && len > 0) {
                dst[2].t[0] += (a.vx * len) >> 12;
                dst[2].t[1] += (a.vy * len) >> 12;
                dst[2].t[2] += (a.vz * len) >> 12;
            }

            // Called through a cast where the bytes need it: it passes 3 arguments to a function that takes 2.
            ((void (*)(VECTOR *, VECTOR *, VECTOR *))Boxing_CrossNormalize_8010A51C)(&b, &c, &d);
            dst->m[0][0] = c.vx;
            dst->m[1][0] = c.vy;
            dst->m[2][0] = c.vz;
            dst->m[0][1] = b.vx;
            dst->m[1][1] = b.vy;
            dst->m[2][1] = b.vz;
            dst->m[0][2] = d.vx;
            dst->m[1][2] = d.vy;
            dst->m[2][2] = d.vz;
            // Called through a cast where the bytes need it: it passes 3 arguments to a function that takes 2.
            ((void (*)(VECTOR *, VECTOR *, VECTOR *))Boxing_CrossNormalize_8010A51C)(&b, &c, &a);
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
                RotMatrix(&sp[4], &m);
                MulMatrix(&dst[4], &m);
            }
            break;
        }
    }
}
