#include "ctx.h"

typedef struct {
    u8 pad[0x8142];
    u16 unk8142;
    u8 pad8144[0x8260 - 0x8144];
    SVECTOR unk8260;
    s32 unk8268;
    s32 unk826C;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern SVECTOR D_800BF748;
extern s32 func_800303E0(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);

s32 func_80087D64(SVECTOR *pos, s16 range, s16 *out) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;
    s32 dist;
    s32 left;
    s32 right;
    s32 c;
    s32 dx, dy, dz;

    out[1] = 0;
    out[0] = 0;
    dx = D_800BF748.vx - pos->vx;
    dy = D_800BF748.vy - pos->vy;
    dz = D_800BF748.vz - pos->vz;
    dist = func_800303E0(dx * dx + dy * dy + dz * dz);
    if (range < dist) {
        return 0;
    }
    if (dist <= 0x800) {
        left = 0x1000;
        right = left;
    } else {
        left = ((range - dist) << 12) / (range - 0x800);
        right = left;
    }
    if (D_800EC410.unk8142 != 0) {
        sp20 = D_800EC410.unk8260;
        sp10.vx = pos->vx - sp20.vx;
        sp10.vy = 0;
        sp10.vz = pos->vz - sp20.vz;
        func_80030200(&sp10, &sp18);
        sp10.vy = 0;
        sp10.vx = D_800EC410.unk8268 - sp20.vx;
        sp10.vz = D_800EC410.unk826C - sp20.vz;
        func_80030200(&sp10, &sp28);
        c = -sp28.vz * sp18.vx + sp28.vx * sp18.vz;
        if (c > 0) {
            c >>= 12;
            right = right * (0x1000 - c) / 4096;
        } else {
            c = -c;
            c /= 4096;
            left = left * (0x1000 - c) / 4096;
        }
    }
    out[1] = right;
    out[0] = left;
    if (right < 8 && left < 8) {
        return 0;
    }
    return 1;
}
