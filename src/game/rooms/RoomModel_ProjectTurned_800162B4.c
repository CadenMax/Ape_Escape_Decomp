#include "ctx.h"
#include "gte_extra.h"

typedef struct {
    u8 pad[0x12];
    u16 n;
} Model;

typedef struct {
    Model *model;
    u8 pad4[8];
    SVECTOR *v;
    u8 pad10[0xC];
    s32 flags;
} Obj;

typedef struct {
    s32 sxy;
    s32 sz;
} Out;

typedef struct {
    s16 x, y, z, pad;
    SVECTOR v[3];
} Scr;

#define SV1(d, qq) { SVECTOR *q = (qq); d.vx = x + (q)->vz; d.vy = y + (q)->vy; d.vz = z - (q)->vx; }
#define SV2(d, qq) { SVECTOR *q = (qq); d.vx = x - (q)->vx; d.vy = (q)->vy + y; d.vz = z - (q)->vz; }
#define SV3(d, qq) { SVECTOR *q = (qq); d.vx = x - (q)->vz; d.vy = (q)->vy + y; d.vz = (q)->vx + z; }

#define D1(d, q) { s32 a = (q)->vz, b = (q)->vy, c = (q)->vx; d.vx = x + a; d.vy = y + b; d.vz = z - c; }
#define D1A(d, q) { s32 a, b, c; ld_svzyx_m(q, a, b, c); d.vx = x + a; d.vy = y + b; d.vz = z - c; }
#define D2(d, q) d.vx = x - (q)->vx; d.vy = (q)->vy + y; d.vz = z - (q)->vz;
#define D3(d, q) d.vx = x - (q)->vz; d.vy = (q)->vy + y; d.vz = (q)->vx + z;
#define STORE(o) gte_stsxy3sz3_s8(o);
#define EP(d, qq, wofs) { w = *(s32 *)(wofs); vz = (qq)->vz; hi = w >> 16; w = (w << 16) >> 16; d.vx = x + w; d.vy = y + hi; d.vz = z + vz; }
#define EL(d, qq, wofs) { w2 = *(s32 *)(wofs); vz2 = (qq)->vz; hi2 = w2 >> 16; w2 = (w2 << 16) >> 16; w2 += x; d.vx = w2; w2 = hi2 + y; d.vy = w2; w2 = vz2 + z; d.vz = w2; }
typedef union { Scr *p; u32 i; } SP;

#define s (sp.p)
void RoomModel_ProjectTurned_800162B4(Obj *o, Out *out) {
    SP sp = { (Scr *)0x1F8003C8 };
    SVECTOR *p;
    SVECTOR *q;
    SVECTOR *pp;
    s32 n;
    s32 x, y, z;
    s32 i;
    s32 w, hi, vz;
    s32 w2, hi2, vz2;

    p = o->v;
    n = o->model->n;
    // dead store: the extra definition of x makes GCC load s->x..z as lhu + sign-extend
    // and changes the scheduling; needed for the byte match
    if (p) x = 0;
    x = s->x;
    y = s->y;
    z = s->z;
    // empty do/while(0): scheduling barrier that keeps the o->flags load after the x/y/z loads; needed for the byte match
    do {} while (0);

    switch ((o->flags >> 10) & 3) {
    case 1:
        D1(s->v[0], &p[0]);
        D1(s->v[1], &p[1]);
        D1A(s->v[2], &p[2]);

        for (i = 0; i < n; i += 3) {
            gte_ldv3_m(&s->v[0], &s->v[1], &s->v[2]);
            gte_rtpt();
            SV1(s->v[0], p + 3);
            SV1(s->v[1], p + 4);
            SV1(s->v[2], p + 5);
            STORE(out);
            out += 3;
            p += 3;
        }
        break;
    case 2:
        D2(s->v[0], &p[0]);
        D2(s->v[1], &p[1]);
        D2(s->v[2], &p[2]);

        for (i = 0; i < n; i += 3) {
            gte_ldv3_m(&s->v[0], &s->v[1], &s->v[2]);
            gte_rtpt();
            SV2(s->v[0], p + 3);
            SV2(s->v[1], p + 4);
            SV2(s->v[2], p + 5);
            STORE(out);
            out += 3;
            p += 3;
        }
        break;
    case 3:
        D3(s->v[0], &p[0]);
        D3(s->v[1], &p[1]);
        D3(s->v[2], &p[2]);

        for (i = 0; i < n; i += 3) {
            gte_ldv3_m(&s->v[0], &s->v[1], &s->v[2]);
            gte_rtpt();
            SV3(s->v[0], p + 3);
            SV3(s->v[1], p + 4);
            SV3(s->v[2], p + 5);
            STORE(out);
            out += 3;
            p += 3;
        }
        break;
    default:
        i = 0;
        EP(s->v[0], &p[0], &p[0].vx);
        EP(s->v[1], &p[1], &p[1].vx);
        EP(s->v[2], &p[2], &p[2].vx);

        for (; i < n; i += 3) {
            gte_ldv3c(&s->v[0]);
            gte_rtpt();
            EL(s->v[0], &p[i + 3], &p[i + 3].vx);
            EL(s->v[1], &p[i + 4], &p[i + 4].vx);
            EL(s->v[2], &p[i + 5], &p[i + 5].vx);
            STORE(out);
            out += 3;
        }
        break;
    }
}
