#include "ctx.h"

typedef struct {
    u32 flags;
    u16 pad4;
    u16 nkeys;
    u8 pad8[4];
    u16 tblofs;
    u8 padE[4];
    u16 nverts;
} Hdr;

typedef struct {
    Hdr *hdr;
    u8 pad4[8];
    SVECTOR *keys;
    u8 pad10[8];
    u16 frame;
} Anim;

typedef struct {
    SVECTOR base;
    SVECTOR cur;
} Scr;

void RoomModel_ProjectMorph_800168E8(Anim *a, s32 *out) {
    Scr *s = (Scr *)0x1F8003C8;
    Hdr *h;
    s32 n;
    u32 frame;
    u16 key;
    SVECTOR *p0;
    SVECTOR *p1;
    s32 i;
    s32 x, y, d;

    h = a->hdr;
    n = h->nverts;

    if (h->flags & 0x2000) {
        frame = a->frame;
        key = frame >> 12;
        p0 = &a->keys[key * n];

        if (key == h->nkeys - 1) {
            p1 = a->keys;
        } else {
            p1 = p0 + n;
        }
    } else {
        { u16 *tbl = (u16 *)((u32 *)h + h->tblofs); frame = tbl[a->frame + 1]; }
        key = frame >> 12;
        p0 = &a->keys[key * n];

        if (key == h->nkeys - 1) {
            p1 = a->keys;
        } else {
            p1 = p0 + n;
        }
    }

    frame &= 0xFFF;

    for (i = 0; i < n; i++) {
        x = p0[i].vx;
        y = p1[i].vx;
        gte_lddp(frame);
        d = y - x;
        s->cur.vx = s->base.vx + x;
        gte_ldir1(d);
        x = p0[i].vy;
        y = p1[i].vy;
        d = y - x;
        s->cur.vy = s->base.vy + x;
        gte_ldir2(d);
        x = p0[i].vz;
        y = p1[i].vz;
        d = y - x;
        s->cur.vz = s->base.vz + x;
        gte_ldir3(d);
        gte_gpf12();
        gte_stmacv(x, y, d);
        s->cur.vx += x;
        s->cur.vy += y;
        s->cur.vz += d;
        gte_ldv0(&s->cur);
        gte_rtps();
        gte_stsxy(out);
        gte_stsz(out + 1);
        out += 2;
    }
}
