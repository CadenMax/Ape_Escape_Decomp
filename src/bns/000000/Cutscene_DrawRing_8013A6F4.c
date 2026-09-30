#include "ctx.h"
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
    u32 xy;
    u32 pad;
} E8;

typedef struct {
    s16 x, y;
    u32 pad;
} O8;

typedef struct {
    E8 a[15];
    E8 b[15];
    O8 c[15];
    u32 rgbc;
    s32 inited;
} Ring;

typedef struct {
    s16 x, y;
} Pt;

extern Ring D_8013C600_ring;
extern u32 D_8013C768_ringColor;

extern void func_800A3820(void *, s32, s32);
extern void Cutscene_InitRing_8013A4D0(void *, s32, s32);
extern void func_80031990(E8 *, E8 *, s32, s32);

PolyF4 *Cutscene_DrawRing_8013A6F4(u32 *ot, PolyF4 *p, Pt *pos, s32 arg3) {
    Pt tmp;
    s32 i;
    s32 j;
    Ring *r;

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
        p->x2 = D_8013C600_ring.c[j].x + pos->x;
        p->y2 = D_8013C600_ring.c[j].y + pos->y;
        p->x3 = D_8013C600_ring.c[i].x + pos->x;
        p->y3 = D_8013C600_ring.c[i].y + pos->y;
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
    p->x2 = D_8013C600_ring.c[0].x + pos->x;
    p->y2 = D_8013C600_ring.c[0].y + pos->y;
    p->x3 = D_8013C600_ring.c[i].x + pos->x;
    p->y3 = D_8013C600_ring.c[i].y + pos->y;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }
    return p + 1;
}
