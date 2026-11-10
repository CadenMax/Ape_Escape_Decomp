#include "ctx.h"
#include "boxer.h"
#include "libgte.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// Ends here: the 4 bytes after it (0xFF00, 0x0001) are not part of it; no name, pointer or relocation in any image reaches them.
s16 D_8012CDA8_boneParents[14] = { -1, 0, 1, 1, 1, 3, 4, 0, 0, 7, 8, 9, 10, 2 };

typedef struct {
    s16 p[3];
    u16 r[3];
} Key;

typedef struct {
    s16 n;
    u16 nb;
    Key k[1];
} Anim;

void Boxing_PoseFromAnim_8010A720(Boxer *o, s16 x, s16 y, s16 z, s32 facing, s32 fallAngle) {
    MATRIX mt;
    MATRIX m3;
    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    SVECTOR unused;
    s16 i;
    MATRIX *dst;
    MATRIX *src;
    Key *cur;
    Key *nxt;
    s16 frac;
    s32 frame;
    s16 nb;
    u16 nbu;
    s32 d;
    s32 e;

    sv.vx = 0;
    sv.vz = 0;
    sv.vy = facing + fallAngle;
    RotMatrix(&sv, &m1);
    sv.vx = 0;
    sv.vy = facing;
    sv.vz = 0;
    RotMatrix(&sv, &m2);
    o->bodyMat = m1;
    o->bodyMatInv.m[0][0] = m1.m[0][0];
    o->bodyMatInv.m[1][0] = m1.m[0][1];
    o->bodyMatInv.m[2][0] = m1.m[0][2];
    o->bodyMatInv.m[0][1] = m1.m[1][0];
    o->bodyMatInv.m[1][1] = m1.m[1][1];
    o->bodyMatInv.m[2][1] = m1.m[1][2];
    o->bodyMatInv.m[0][2] = m1.m[2][0];
    o->bodyMatInv.m[1][2] = m1.m[2][1];
    o->bodyMatInv.m[2][2] = m1.m[2][2];
    ApplyMatrixSV(&m2, &o->pose[1], &sv);
    m1.t[0] = x + sv.vx;
    m1.t[1] = y + sv.vy;
    m1.t[2] = z + sv.vz;

    frac = (o->animFrame >> 1) & 0x3F;
    frame = o->animFrame >> 7;
    cur = (Key *)o->anim;
    nbu = ((Anim *)cur)->nb;

    if (frame + 1 == ((Anim *)cur)->n) {
        frac = 0;
    }

    nb = nbu;
    cur = &((Anim *)cur)->k[frame * nb];
    nxt = &cur[nb];
    for (i = -1; i < 13; cur++, nxt++, i++) {
        if (i < 0) {
            dst = &m3;
            src = &m1;
        } else {
            dst = &o->bones[i];

            if (i == 0) {
                src = &m3;
            } else {
                src = &o->bones[D_8012CDA8_boneParents[i]];
            }
        }

        if (frac == 0) {
            sv.vx = -cur->r[0];
            sv.vy = cur->r[1];
            sv.vz = -cur->r[2];
            RotMatrixZYX(&sv, &mt);
            *dst = *src;
            MulMatrix(dst, &mt);
            sv.vx = -cur->p[0];
            sv.vy = cur->p[1];
            sv.vz = -cur->p[2];
            ApplyMatrixSV(src, &sv, &sv);
        } else {
            d = nxt->r[0] - cur->r[0];
            e = (d & 0x800) ? (d | 0xF000) : (d & 0xFFF);
            sv.vx = -cur->r[0] - (s16)e * frac / 64;
            d = nxt->r[1] - cur->r[1];
            e = (d & 0x800) ? (d | 0xF000) : (d & 0xFFF);
            sv.vy = cur->r[1] + (s16)e * frac / 64;
            d = nxt->r[2] - cur->r[2];
            e = (d & 0x800) ? (d | 0xF000) : (d & 0xFFF);
            sv.vz = -cur->r[2] - (s16)e * frac / 64;
            RotMatrixZYX(&sv, &mt);
            *dst = *src;
            MulMatrix(dst, &mt);
            sv.vx = -cur->p[0] - (nxt->p[0] - cur->p[0]) * frac / 64;
            sv.vy = cur->p[1] + (nxt->p[1] - cur->p[1]) * frac / 64;
            sv.vz = -cur->p[2] - (nxt->p[2] - cur->p[2]) * frac / 64;
            ApplyMatrixSV(src, &sv, &sv);
            dst->t[0] += sv.vx;
            dst->t[1] += sv.vy;
            dst->t[2] += sv.vz;
            continue;

        }

        dst->t[0] += sv.vx;
        dst->t[1] += sv.vy;
        dst->t[2] += sv.vz;
    }

    dst = &o->bones[i];
    src = &o->bones[D_8012CDA8_boneParents[i]];
    RotMatrix(&o->pose[16], &mt);
    *dst = *src;
    MulMatrix(dst, &mt);
    sv.vx = -cur->p[0];
    sv.vy = cur->p[1];
    sv.vz = -cur->p[2];
    ApplyMatrixSV(src, &sv, &sv);
    dst->t[0] += sv.vx;
    dst->t[1] += sv.vy;
    dst->t[2] += sv.vz;
}
