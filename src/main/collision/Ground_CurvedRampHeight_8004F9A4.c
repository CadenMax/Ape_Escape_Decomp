#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    s16 unk8;
    s16 d;
    u8 padC[4];
    u8 type;
    u8 pad11[0x24 - 0x11];
    s16 unk24;
    s16 unk26;
} Obj;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos;

typedef struct {
    s32 x;
    s32 z;
} Pos2;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vec;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec;

extern s32 Ground_CurvedRampCentre_8004FE68(Obj *, Pos2 *);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Ground_CurvedRampQuadrant_8004FCAC(Obj *, Pos *, s32, s16 *);
extern void func_800301BC(Vec *, SVec *);
extern s32 func_800145F0(s32, s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 Ground_CurvedRampHeight_8004F9A4(Obj *o, Pos *p, Pos *q, s16 *out) {
    Vec v;
    SVec sv;
    Pos2 c;
    s16 ang[2];
    s32 m;
    s32 r;
    s32 s;
    s32 d;
    s32 t;
    s32 a;
    s32 k;
    s32 lim;
    s32 res;

    m = q->x;
    if (o->y < -q->z + p->y) return -1;
    Ground_CurvedRampCentre_8004FE68(o, &c);
    s = o->w - o->unk24;
    r = o->unk24 + o->w;
    if (r == 0) r = 1;
    d = Vec_Length_80046638(c.x - p->x, 0, c.z - p->z);
    if (s + m < ABS(r - d)) {
        return -2;
    }
    if (Ground_CurvedRampQuadrant_8004FCAC(o, p, m, ang) < 0) {
        return -3;
    }
    v.vx = p->x - c.x;
    v.vy = 0;
    v.vz = p->z - c.z;
    func_800301BC(&v, &sv);
    a = func_800145F0(sv.vz, sv.vx);
    if (a < 0) {
        a += 0x1000;
    }
    if ((a & 0x3FF) == 0) {
        if (a == ang[0]) {
            a++;
        } else if (a == ang[1]) {
            a--;
        }
        if (a < 0) {
            a += 0x1000;
        }
    }
    k = o->unk26;
    t = (o->unk8 - k) * (a % 0x400);
    res = k + t / 0x400;
    v.vx = p->z - c.z;
    v.vy = 0;
    v.vz = p->x - c.x;
    func_800301BC(&v, &sv);
    out[0] = ((((o->unk8 - o->unk26) * sv.vx) / 4096) * 204800) / (r * 628);
    out[1] = ((((o->unk26 - o->unk8) * sv.vz) / 4096) * 204800) / (r * 628);
    return res;
}
