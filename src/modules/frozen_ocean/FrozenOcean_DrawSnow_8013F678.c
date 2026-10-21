#include "ctx.h"
#include "inline_n.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 code;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    u8 pad0[8];
    s32 sx;
    s32 sy;
    s32 otz;
    u32 sxy;
    u8 pad18[4];
    u16 seed0;
    u16 seed1;
    SVECTOR pos;
    SVECTOR cam;
} Scratch;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s8 flag;
    u8 speed;
} Drop;

typedef union { u16 u; s16 s; } H16;
typedef struct {
    H16 dx;                             // x of the push area's per-frame move (RoomObjKind09_AreaPush dx = unk2A * unk1C); -3 = none, DrawSnow resets it every frame; DrawSnow adds it x4 (clamped +-0x40) to every flake's x
    H16 dz;                             // z of the push area's per-frame move (AreaPush dz = unk2E * unk1C); -3 = none (see dx)
} Wind;

extern Game D_800EC410_game;
extern Wind D_80141B38_snowWind;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern MATRIX D_800E7980_viewMatrix;
extern Drop D_80141408_snowFlakes[];

extern s32 SquareRoot0(s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Runs through the handler table's update-only trailing entry (init word 0), not a mechanism entry.
s32 FrozenOcean_DrawSnow_8013F678(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    PolyFT4 *p;
    Tag *ot;
    Drop *d;
    s32 i;
    s32 wx;
    s32 wz;
    s32 fall;
    s32 ox;
    s32 oz;
    s32 w;
    s32 h;
    s16 a;
    s16 b;
    u32 t;
    s32 tx;
    s32 ty;
    u16 r0;
    u16 r1;

    wx = D_80141B38_snowWind.dx.u;
    wz = D_80141B38_snowWind.dz.u;
    sp->cam = D_800EC410_game.cameraEye;

    if ((s16)wx != -3 && (s16)wz != -3) {
        fall = SquareRoot0((s16)wx * (s16)wx + (s16)wz * (s16)wz) * 2;
        if (fall < 0xC) {
            fall = 0xC;
        }

        a = (s16)wx * 4;
        t = (s16)wx * 4; if (a >= -0x40) { if (a > 0x40) t = 0x40; } else t = -0x40; wx = t;
        b = (s16)wz * 4;
        t = (s16)wz * 4; if (b >= -0x40) { if (b > 0x40) t = 0x40; } else t = -0x40; wz = t;
        sp->cam = D_800EC410_game.cameraAt;
    } else {
        fall = 0xC;
    }

    D_80141B38_snowWind.dz.s = -3;
    D_80141B38_snowWind.dx.s = -3;
    sp->seed0 = D_800AE9D0_rand1;
    sp->seed1 = D_800AE9D2_rand2;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    i = 0xE5;
    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    d = D_80141408_snowFlakes;
    ox = (s16)wx << 3;
    oz = (s16)wz << 3;

    for (; i >= 0; i--, d++) {
        if (d->flag == 0) {
            d->flag = 1;
            r0 = sp->seed0 * 5 + 1;
            r1 = sp->seed1 * 5 + 1;
            sp->seed0 = r0;
            sp->seed1 = r1;
            d->x = (((r0 >> 8) - 0x80) << 4) + ((r1 >> 6) & 0x3FC) - ox;
            r1 = sp->seed1 * 5 + 1;
            r0 = sp->seed0 * 5 + 1;
            sp->seed1 = r1;
            sp->seed0 = r0;
            d->z = (((r1 >> 8) - 0x80) << 4) + ((r0 >> 6) & 0x3FC) - oz;
            d->y = -0x464;
            r1 = sp->seed1 * 5 + 1;
            sp->seed1 = r1;
            d->speed = (r1 >> 8) & 0xF;
        }

        d->x += wx;
        d->y += d->speed + fall;
        d->z += wz;
        {
        s16 lim; s32 yy; lim = sp->cam.vy + 0x200; yy = sp->cam.vy + d->y; if (lim < yy) {
            d->flag = 0;
            continue;
        }
        }

        sp->pos.vx = sp->cam.vx + d->x;
        sp->pos.vy = sp->cam.vy + d->y;
        sp->pos.vz = sp->cam.vz + d->z;
        gte_ldv0(&sp->pos);
        gte_rtps();
        gte_stsxy(&sp->sxy);
        gte_stszotz(&sp->otz);
        ty = sp->sxy;
        tx = ty;
        ty >>= 16;
        tx &= 0xFFFF;
        sp->sy = ty;
        sp->sx = tx;
        if ((u32)(sp->sx + 0x20) < 0x1C1 && sp->sy >= -0x20 && sp->sy < 0x121) {
            if ((u32)(sp->otz - 1) >= 0xFFF) {
                d->flag = 0;
            } else {
                w = 0x11F0 / sp->otz;
                h = 0xF60 / sp->otz;
                p->tag.len = 9;
                p->code = 0x2F000000;
                p->xy0 = sp->sxy;
                p->xy1 = (sp->sy << 16) | ((sp->sx + w) & 0xFFFF);
                p->xy2 = ((sp->sy + h) << 16) | (sp->sx & 0xFFFF);
                p->xy3 = ((sp->sy + h) << 16) | ((sp->sx + w) & 0xFFFF);
                p->uv0 = 0x7CAC00C0;
                p->uv1 = 0x7C00EF;
                p->uv2 = 0x2FC0;
                p->uv3 = 0x2FEF;
                p->tag.addr = ot[2].addr;
                ot[2].addr = (u32)p;
                p++;
            }
        }
    }

    D_800EC410_game.prim = (u8 *)p;
    D_800AE9D0_rand1 = sp->seed0;
    D_800AE9D2_rand2 = sp->seed1;
    return 0;
}
