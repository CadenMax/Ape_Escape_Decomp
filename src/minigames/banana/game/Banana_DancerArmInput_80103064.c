#include "ctx.h"
#include "libgpu.h"
#include "banana.h"
#include "libc.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_80118CD0_armMoved[4];
extern u8 D_80118CD4_armStill[4];
extern s8 D_80118CD8_armShakeTimer[4];

// The dancer seen idx arm-input records further on, so that e->in is o->input[idx]: the bytes add idx * 11 to the
// dancer pointer and keep the 0x22C offset in every access, which &o->input[idx] does not compile to.
typedef struct {
    u8 pad[0x22C];
    BananaArmInput in;
} Ent;

#define E(o, i) ((Ent *)((u8 *)(o) + (i) * 11))

#define SETUV(p, u, v, w, h) \
    (p)->u0 = (u);           \
    (p)->v0 = (v);           \
    (p)->u1 = (u) + (w);     \
    (p)->v1 = (v);           \
    (p)->u2 = (u);           \
    (p)->v2 = (v) + (h);     \
    (p)->u3 = (u) + (w);     \
    (p)->v3 = (v) + (h)

void Banana_DancerArmInput_80103064(BananaDancer *o, BananaPad *pad, s32 idx, s32 x, s32 y, s32 unused, s32 ang) {
    s32 tbl[2] = { 4, 5 };
    u8 dir;
    s32 mag;
    Ent *e;
    s32 d;
    s32 st;
    s32 f;

    dir = 0;

    if (x + y != 0) {
        if (((s32 (*)(s32))abs)(ang) > 0x700) {
            dir = 1;
        } else if (ang >= 0x500 && ang <= 0x700) {
            dir = 2;
        } else if (ang >= 0x300 && ang <= 0x500) {
            dir = 3;
        } else if (ang >= 0x100 && ang <= 0x300) {
            dir = 4;
        } else if (((s32 (*)(s32))abs)(ang) < 0x100) {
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
        s32 ex = o->input[idx].x;
        s32 ey = o->input[idx].y;

        D_80118CD4_armStill[idx] = x >= ex - 2 && x <= ex + 2 && y >= ey - 2 && y <= ey + 2;
    }

    st = o->input[idx].state;
    if (st < 5) if (st >= 2) {
        if (D_80118CD4_armStill[idx]) {
            if (--D_80118CD8_armShakeTimer[idx] < 0) {
                D_80118CD8_armShakeTimer[idx] = 3;
                o->input[idx].prev = o->input[idx].state;
                o->input[idx].state = BANANA_ARM_INPUT_SHAKE;
                o->input[idx].flag = 0;
                o->input[idx].dir2 = dir;
                o->input[idx].timer = 0;
                o->input[idx].cnt = 2;
            }
        } else {
            D_80118CD8_armShakeTimer[idx] = 3;
        }
    }

    switch (o->input[idx].state) {
    case BANANA_ARM_INPUT_IDLE:
        if (dir == 0) {
            if (o->input[idx].dir) {
                o->input[idx].prev = o->input[idx].state;
                o->input[idx].state = BANANA_ARM_INPUT_SHAKE;
                o->input[idx].flag = 0;
                o->input[idx].dir2 = dir;
                o->input[idx].timer = 0;
                o->input[idx].cnt = 2;
            }
        } else if (!D_80118CD4_armStill[idx]) {
            o->input[idx].state = BANANA_ARM_INPUT_MOVE;
            o->input[idx].dir2 = dir;
            o->input[idx].flag = 0;
        }

        D_80118CD0_armMoved[idx] = 0;
        o->input[idx].dir = dir;
        break;
    case BANANA_ARM_INPUT_MOVE:
        D_80118CD0_armMoved[idx] = 1;

        if (dir != o->input[idx].dir && mag > 0x1000) {
            u8 prev, next;

            prev = o->input[idx].dir - 1 > 0 ? o->input[idx].dir - 1 : 8;
            next = o->input[idx].dir + 1 < 9 ? o->input[idx].dir + 1 : 1;

            if (prev == dir) {
                o->input[idx].state = BANANA_ARM_INPUT_TURN_CCW;
            } else if (next == dir) {
                o->input[idx].state = BANANA_ARM_INPUT_TURN_CW;
            }
        }

        o->input[idx].dir = dir;
        break;
    case BANANA_ARM_INPUT_TURN_CCW:
        {
        Ent *e;
        u8 prev;

        e = E(o, idx);
        if (dir != e->in.dir) {
            prev = e->in.dir - 1 > 0 ? e->in.dir - 1 : 8;
            f = mag > 0x1000;
            if (!f || prev != dir) {
                e->in.state = BANANA_ARM_INPUT_MOVE;
                e->in.dir2 = dir;
                e->in.flag = 0;
            } else if (e->in.dir2 == prev) {
                e->in.flag = 1;
            }
        }
        }

        o->input[idx].dir = dir;
        break;
    case BANANA_ARM_INPUT_TURN_CW:
        {
        Ent *e;
        u8 next;

        e = E(o, idx);
        if (dir != e->in.dir) {
            next = e->in.dir + 1 < 9 ? e->in.dir + 1 : 1;
            f = mag > 0x1000;
            if (!f || next != dir) {
                e->in.state = BANANA_ARM_INPUT_MOVE;
                e->in.dir2 = dir;
                e->in.flag = 0;
            } else if (e->in.dir2 == next) {
                e->in.flag = 1;
            }
        }
        }

        o->input[idx].dir = dir;
        break;
    case BANANA_ARM_INPUT_SHAKE:
        if (!D_80118CD4_armStill[idx]) {
            o->input[idx].state = BANANA_ARM_INPUT_MOVE;
            o->input[idx].dir2 = dir;
            o->input[idx].flag = 0;
            o->input[idx].jx = 0;
            o->input[idx].jy = 0;
            SETUV(&o->prims[0][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
            SETUV(&o->prims[1][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
        } else {
            e = E(o, idx);
            if (e->in.cnt < 0) {
                e->in.state = BANANA_ARM_INPUT_IDLE;
                e->in.jx = 0;
                e->in.jy = 0;
                SETUV(&o->prims[0][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
                SETUV(&o->prims[1][tbl[idx]], 0, 0x64, 0x1E, 0x1E);
            } else {
                if (D_80118CD0_armMoved[idx]) {
                    Banana_PadMotorPulse_80101818(pad, 0, 0, 1);
                }

                if (--e->in.timer < 0) {
                    e->in.timer = 4;
                    e->in.cnt--;
                    e->in.jx = (rand() - 0x3FFF) % 2;
                    e->in.jy = (rand() - 0x3FFF) % 2;

                    if (e->in.cnt & 1) {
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
        d = (x - e->in.x) * (x - e->in.x) + (y - e->in.y) * (y - e->in.y);
        d /= 10;
        if (d > 0xFA) {
            d = 0xFA;
        }

        if (d < 0x3C) {
            d = 0x3C;
        }

        Banana_PadSetMotor_80101844(pad, 0, 1, d, 4, 0);
        e->in.x = x;
        e->in.y = y;
    }

    o->off[tbl[idx]].x = o->input[idx].x / 4 + o->input[idx].jx;
    o->off[tbl[idx]].y = o->input[idx].y / 4 + o->input[idx].jy;
}
