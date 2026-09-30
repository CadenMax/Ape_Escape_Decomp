#include "ctx.h"

typedef struct {
    s16 p[3];
    u16 r[3];
} Key;

typedef struct {
    s16 n;
    u16 nb;
    Key k[1];
} Anim;

typedef struct {
    u8 pad0[0x54];
    MATRIX mats[14];
    SVECTOR unk214;
    SVECTOR unk21C;
    u8 pad224[0x294 - 0x224];
    SVECTOR unk294;
    MATRIX unk29C;
    s16 unk2BC[3][3];
    u8 pad2CE[0x3B0 - 0x2CE];
    Anim *unk3B0;
    s16 unk3B4;
} Obj;

extern s16 D_8012CDA8_boneParents[];
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void func_8011D228(SVECTOR *, MATRIX *);
extern void func_8011C9A8(MATRIX *, MATRIX *);
extern void func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *);

void Boxing_PoseFromAnim_8010A720(Obj *o, s16 x, s16 y, s16 z, s32 a4, s32 a5) {
    MATRIX mt;
    MATRIX m3;
    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    SVECTOR unused;
    SVECTOR *v;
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
    s16 zz;

    sv.vx = 0;
    sv.vz = 0;
    sv.vy = a4 + a5;
    func_8011CF98(&sv, &m1);
    sv.vx = 0;
    sv.vy = a4;
    sv.vz = 0;
    func_8011CF98(&sv, &m2);
    o->unk29C = m1;
    o->unk2BC[0][0] = m1.m[0][0];
    o->unk2BC[1][0] = m1.m[0][1];
    o->unk2BC[2][0] = m1.m[0][2];
    o->unk2BC[0][1] = m1.m[1][0];
    o->unk2BC[1][1] = m1.m[1][1];
    o->unk2BC[2][1] = m1.m[1][2];
    o->unk2BC[0][2] = m1.m[2][0];
    o->unk2BC[1][2] = m1.m[2][1];
    o->unk2BC[2][2] = m1.m[2][2];
    func_8011CB08(&m2, &o->unk21C, &sv);
    m1.t[0] = x + sv.vx;
    m1.t[1] = y + sv.vy;
    m1.t[2] = z + sv.vz;

    frac = (o->unk3B4 >> 1) & 0x3F;
    frame = o->unk3B4 >> 7;
    cur = (Key *)o->unk3B0;
    nbu = ((Anim *)cur)->nb;
    if (frame + 1 == ((Anim *)cur)->n) {
        frac = 0;
    }
    nb = (s16)nbu;
    cur = &((Anim *)cur)->k[frame * nb];
    nxt = &cur[nb];
    for (i = -1; i < 13; cur++, nxt++, i++) {
        if (i < 0) {
            dst = &m3;
            src = &m1;
        } else {
            dst = &o->mats[i];
            if (i == 0) {
                src = &m3;
            } else {
                src = &o->mats[D_8012CDA8_boneParents[i]];
            }
        }
        if (frac == 0) {
            sv.vx = -cur->r[0];
            sv.vy = cur->r[1];
            sv.vz = -cur->r[2];
            func_8011D228(&sv, &mt);
            *dst = *src;
            func_8011C9A8(dst, &mt);
            sv.vx = -cur->p[0];
            sv.vy = cur->p[1];
            sv.vz = -cur->p[2];
            func_8011CB08(src, &sv, &sv);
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
            func_8011D228(&sv, &mt);
            *dst = *src;
            func_8011C9A8(dst, &mt);
            sv.vx = -cur->p[0] - (nxt->p[0] - cur->p[0]) * frac / 64;
            sv.vy = cur->p[1] + (nxt->p[1] - cur->p[1]) * frac / 64;
            sv.vz = -cur->p[2] - (nxt->p[2] - cur->p[2]) * frac / 64;
            func_8011CB08(src, &sv, &sv);
            dst->t[0] += sv.vx;
            dst->t[1] += sv.vy;
            dst->t[2] += sv.vz;
            continue;

        }
        do {
        dst->t[0] += sv.vx;
        dst->t[1] += sv.vy;
        dst->t[2] += sv.vz;
        } while (0);
    }
    dst = &o->mats[i];
    src = &o->mats[D_8012CDA8_boneParents[i]];
    func_8011CF98(&o->unk294, &mt);
    *dst = *src;
    func_8011C9A8(dst, &mt);
    sv.vx = -cur->p[0];
    sv.vy = cur->p[1];
    sv.vz = -cur->p[2];
    func_8011CB08(src, &sv, &sv);
    dst->t[0] += sv.vx;
    dst->t[1] += sv.vy;
    dst->t[2] += sv.vz;
}
