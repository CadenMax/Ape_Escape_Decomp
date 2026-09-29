#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 flags;
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    s16 h;
    s16 d;
    u8 pad10[0x20];
} Entry;

typedef struct {
    u16 count;
    u8 pad2[0x4A];
    Entry *entries;
} Unk800E6990;

extern Unk800E6990 D_800E6990_cameraCtl;

s32 func_8004BDB8(SVECTOR *p) {
    SVECTOR v[4];
    Entry *e;
    s32 i;
    s16 x, y, z;
    s16 hw, hh, hd;
    s16 x0, x1, y0, y1, z0, z1;

    e = D_800E6990_cameraCtl.entries;
    if (D_800E6990_cameraCtl.count == 0) {
        return -1;
    }
    for (i = 0; i < D_800E6990_cameraCtl.count; i++) {
        if ((e[i].flags & 0x6000) == 0x6000) {
            continue;
        }
        if ((e[i].flags & 0x8300) == 0x8100) {
            continue;
        }
        x = e[i].x;
        y = e[i].y;
        z = e[i].z;
        hw = e[i].w / 2;
        hh = e[i].h / 2;
        hd = e[i].d / 2;
        x0 = x - hw;
        x1 = x + hw;
        y0 = y - hh;
        y1 = y + hh;
        z0 = z - hd;
        z1 = z + hd;
        v[0].vx = x0;
        v[2].vx = x0;
        v[0].vy = y0;
        v[0].vz = z0;
        v[3].vx = x0;
        v[1].vx = x1;
        v[1].vy = y0;
        v[1].vz = z0;
        v[2].vy = y0;
        v[2].vz = z1;
        v[3].vy = y1;
        v[3].vz = z0;
        if (x0 < p->vx && p->vx < x1 && z0 < p->vz && p->vz < z1 && y0 < p->vy && p->vy < y1) {
            return i;
        }
    }
    return -1;
}
