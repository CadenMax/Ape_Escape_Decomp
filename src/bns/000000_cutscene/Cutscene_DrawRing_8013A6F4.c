#include "ctx.h"
#include "cutscene.h"
#include "tag24.h"

typedef struct {
    u8 tag[3];
    u8 len;
    u32 rgbc;
    u32 xy0;
    u32 xy1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

typedef struct {
    s16 x, y;
} Pt;

extern CutRing D_8013C600_ring;
extern u32 D_8013C768_ringColor;

extern void func_800A3820(void *, s32, s32);
extern void Cutscene_InitRing_8013A4D0(void *, s32, s32);
extern void func_80031990(CutRingPt *, CutRingPt *, s32, s32);

PolyF4 *Cutscene_DrawRing_8013A6F4(u32 *ot, PolyF4 *p, Pt *pos, s32 arg3) {
    Pt tmp;
    s32 i;
    s32 j;
    CutRing *r;

    r = &D_8013C600_ring;
    if (r->inited == 0) {
        func_800A3820(&tmp, 0, 4);
        Cutscene_InitRing_8013A4D0(&tmp, 0x180, 0x100);
    }
    for (i = 0; i < 15; i++) {
        r->a[i].xy = *(u32 *)pos;
    }
    func_80031990(D_8013C600_ring.a, D_8013C600_ring.b, 15, arg3);
    ((u8 *)&D_8013C600_ring.rgbc)[3] = 0x29;
    for (i = 0; i < 14; i++) {
        j = i + 1;
        p->len = 5;
        p->rgbc = D_8013C768_ringColor;
        p->xy0 = (&D_8013C600_ring.a[1])[i].xy;
        p->xy1 = D_8013C600_ring.a[i].xy;
        p->x2 = D_8013C600_ring.c[j].v.vx + pos->x;
        p->y2 = D_8013C600_ring.c[j].v.vy + pos->y;
        p->x3 = D_8013C600_ring.c[i].v.vx + pos->x;
        p->y3 = D_8013C600_ring.c[i].v.vy + pos->y;
        {
            u32 t = getaddr24(ot);
            setaddr24m(ot, (u32)p << 8);
            setaddr24(p, t);
        }
        p++;
    }
    {
        u32 *c = &D_8013C600_ring.rgbc;
        p->len = 5;
        p->rgbc = *c;
    }
    p->xy0 = D_8013C600_ring.a[0].xy;
    p->xy1 = D_8013C600_ring.a[i].xy;
    p->x2 = D_8013C600_ring.c[0].v.vx + pos->x;
    p->y2 = D_8013C600_ring.c[0].v.vy + pos->y;
    p->x3 = D_8013C600_ring.c[i].v.vx + pos->x;
    p->y3 = D_8013C600_ring.c[i].v.vy + pos->y;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }
    return p + 1;
}
