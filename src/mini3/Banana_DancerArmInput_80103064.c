#include "ctx.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    s16 x, y;
} Pos;

typedef struct {
    u8 prev;
    u8 state;
    u8 dir;
    u8 dir2;
    s8 cnt;
    s8 timer;
    u8 jx;
    u8 jy;
    s8 x;
    s8 y;
    u8 flag;
} Ent1;

typedef struct {
    u8 pad[0x22C];
    u8 prev;
    u8 state;
    u8 dir;
    u8 dir2;
    s8 cnt;
    s8 timer;
    u8 jx;
    u8 jy;
    s8 x;
    s8 y;
    u8 flag;
} Ent;

typedef struct {
    PolyFT4 prims[2][6];
    Pos pos[6];
    Pos off[6];
    u8 pad210[0x1C];
    Ent1 ent[2];
} Obj;

#define E(o, i) ((Ent *)((u8 *)(o) + (i) * 11))

extern u8 D_80118CD0_armTurning[4];
extern u8 D_80118CD4_armStill[4];
extern s8 D_80118CD8_armShakeTimer[4];

extern s32 func_801077B0(s32);
extern s32 func_80107840(void);
extern void Banana_PadMotorPulse_80101818(void *, s32, s32, s32);
extern void Banana_PadSetMotor_80101844(void *, s32, s32, s32, s32, s32);

#define SETUV(p, u, v, w, h) \
    (p)->u0 = (u);           \
    (p)->v0 = (v);           \
    (p)->u1 = (u) + (w);     \
    (p)->v1 = (v);           \
    (p)->u2 = (u);           \
    (p)->v2 = (v) + (h);     \
    (p)->u3 = (u) + (w);     \
    (p)->v3 = (v) + (h)

void Banana_DancerArmInput_80103064(Obj *o, void *snd, s32 idx, s32 x, s32 y, s32 unused, s32 ang) {
    s32 tbl[2] = { 4, 5 };
    u8 dir;
    s32 mag;
    Ent *e;
    s32 d;
    s32 st;
    s32 f;

    dir = 0;
    if (x + y != 0) {
        if (func_801077B0(ang) > 0x700) {
            dir = 1;
        } else if (ang >= 0x500 && ang <= 0x700) {
            dir = 2;
        } else if (ang >= 0x300 && ang <= 0x500) {
            dir = 3;
        } else if (ang >= 0x100 && ang <= 0x300) {
            dir = 4;
        } else if (func_801077B0(ang) < 0x100) {
            dir = 5;
        } else if (ang >= -0x300 && ang <= -0x100) {
            dir = 6;
        } else if (ang >= -0x500 && ang <= -0x300) {
            dir = 7;
        } else if (ang >= -0x700 && ang <= -0x500) {
            dir = 8;
        }
    }
    mag = x * x + y * y;
    {
        s32 ex = o->ent[idx].x;
        s32 ey = o->ent[idx].y;

        D_80118CD4_armStill[idx] = x >= ex - 2 && x <= ex + 2 && y >= ey - 2 && y <= ey + 2;
    }
    st = o->ent[idx].state;
    if (st < 5) if (st >= 2) {
        if (D_80118CD4_armStill[idx]) {
            if (--D_80118CD8_armShakeTimer[idx] < 0) {
                D_80118CD8_armShakeTimer[idx] = 3;
                o->ent[idx].prev = o->ent[idx].state;
                o->ent[idx].state = 1;
                o->ent[idx].flag = 0;
                o->ent[idx].dir2 = dir;
                o->ent[idx].timer = 0;
                o->ent[idx].cnt = 2;
            }
        } else {
            D_80118CD8_armShakeTimer[idx] = 3;
        }
    }
    switch (o->ent[idx].state) {
    case 0:
        if (dir == 0) {
            if (o->ent[idx].dir) {
                o->ent[idx].prev = o->ent[idx].state;
                o->ent[idx].state = 1;
                o->ent[idx].flag = 0;
                o->ent[idx].dir2 = dir;
                o->ent[idx].timer = 0;
                o->ent[idx].cnt = 2;
            }
        } else if (!D_80118CD4_armStill[idx]) {
            o->ent[idx].state = 4;
            o->ent[idx].dir2 = dir;
            o->ent[idx].flag = 0;
        }
        D_80118CD0_armTurning[idx] = 0;
        o->ent[idx].dir = dir;
        break;
    case 4:
        D_80118CD0_armTurning[idx] = 1;
        if (dir != o->ent[idx].dir && mag > 0x1000) {
            u8 prev, next;

            prev = o->ent[idx].dir - 1 > 0 ? o->ent[idx].dir - 1 : 8;
            next = o->ent[idx].dir + 1 < 9 ? o->ent[idx].dir + 1 : 1;
            if (prev == dir) {
                o->ent[idx].state = 2;
            } else if (next == dir) {
                o->ent[idx].state = 3;
            }
        }
        o->ent[idx].dir = dir;
        break;
    case 2:
        {
        Ent *e;
        u8 prev;

        e = E(o, idx);
        if (dir != e->dir) {
            prev = e->dir - 1 > 0 ? e->dir - 1 : 8;
            f = mag > 0x1000;
            if (!f || prev != dir) {
                e->state = 4;
                e->dir2 = dir;
                e->flag = 0;
            } else if (e->dir2 == prev) {
                e->flag = 1;
            }
        }
        }
        o->ent[idx].dir = dir;
        break;
    case 3:
        {
        Ent *e;
        u8 next;

        e = E(o, idx);
        if (dir != e->dir) {
            next = e->dir + 1 < 9 ? e->dir + 1 : 1;
            f = mag > 0x1000;
            if (!f || next != dir) {
                e->state = 4;
                e->dir2 = dir;
                e->flag = 0;
            } else if (e->dir2 == next) {
                e->flag = 1;
            }
        }
        }
        o->ent[idx].dir = dir;
        break;
    case 1:
        if (!D_80118CD4_armStill[idx]) {
            o->ent[idx].state = 4;
            o->ent[idx].dir2 = dir;
            o->ent[idx].flag = 0;
            o->ent[idx].jx = 0;
            o->ent[idx].jy = 0;
            SETUV(&o->prims[0][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
            SETUV(&o->prims[1][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
        } else {
            e = E(o, idx);
            if (e->cnt < 0) {
                e->state = 0;
                e->jx = 0;
                e->jy = 0;
                SETUV(&o->prims[0][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
                SETUV(&o->prims[1][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
            } else {
                if (D_80118CD0_armTurning[idx]) {
                    Banana_PadMotorPulse_80101818(snd, 0, 0, 1);
                }
                if (--e->timer < 0) {
                    e->timer = 4;
                    e->cnt--;
                    e->jx = (func_80107840() - 0x3FFF) % 2;
                    e->jy = (func_80107840() - 0x3FFF) % 2;
                    if (e->cnt & 1) {
                        SETUV(&o->prims[0][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
                        SETUV(&o->prims[1][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
                    } else {
                        SETUV(&o->prims[0][tbl[idx]], 0x1E, 0x64, -0x1E, 0x1E);
                        SETUV(&o->prims[1][tbl[idx]], 0x1E, 0x64, -0x1E, 0x1E);
                    }
                }
            }
        }
        break;
    }
    if (!D_80118CD4_armStill[idx]) {
        e = E(o, idx);
        d = (x - e->x) * (x - e->x) + (y - e->y) * (y - e->y);
        d /= 10;
        if (d > 0xFA) {
            d = 0xFA;
        }
        if (d < 0x3C) {
            d = 0x3C;
        }
        Banana_PadSetMotor_80101844(snd, 0, 1, (u8)d, 4, 0);
        e->x = x;
        e->y = y;
    }
    o->off[tbl[idx]].x = o->ent[idx].x / 4 + (s8)o->ent[idx].jx;
    o->off[tbl[idx]].y = o->ent[idx].y / 4 + (s8)o->ent[idx].jy;
}
