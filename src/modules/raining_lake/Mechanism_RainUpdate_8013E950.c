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
    Tag tag;
    u32 mode;
    u32 rgb0;
    u32 xy0;
    u32 rgb1;
    u32 xy1;
} LineG2M;

typedef struct {
    u8 pad0[8];
    s32 sx;
    s32 sy;
    s32 otz;
    u32 sxy;
    u32 sxy2;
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
    H16 x;                              // x step added to every drop each frame (read, then reset to -3)
    H16 z;                              // z step added to every drop each frame (read, then reset to -3)
} Wind;

extern Game D_800EC410_game;
extern Wind D_8013FEE8_rainWind;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern MATRIX D_800E7980_viewMatrix;
extern Drop D_8013F7B8_rainDrops[];
extern u8 D_800E69C8_camRadarView;
extern s32 D_800EC310_playerStateFlags;

extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern u16 Room_AreaAt_80079858(s32, s32, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Raining Lake's rain. It is the table's third entry with no init: Mechanisms_StartRoom stops at the null init, but Mechanisms_UpdateRoom keeps going while the update is non-null, and it calls update(0) because grp is 0.
s32 Mechanism_RainUpdate_8013E950(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    PolyFT4 *p;
    Tag *ot;
    Drop *d;
    s32 i;
    s32 wx;
    s32 wz;
    s16 lim;
    s32 k;
    s32 w;
    s32 h;
    s32 f;
    s32 tx;
    s32 ty;
    u16 r0;
    u16 r1;

    sp->cam = D_800EC410_game.cameraEye;
    sp->pos.vx = D_800EC410_game.cameraAt.vx - sp->cam.vx;
    sp->pos.vy = D_800EC410_game.cameraAt.vy - sp->cam.vy;
    sp->pos.vz = D_800EC410_game.cameraAt.vz - sp->cam.vz;
    wx = D_8013FEE8_rainWind.x.u;
    wz = D_8013FEE8_rainWind.z.u;
    VectorNormalSS(&sp->pos, &sp->pos);
    sp->cam.vx += sp->pos.vx >> 2;
    sp->cam.vy += sp->pos.vy >> 2;
    sp->cam.vz += sp->pos.vz >> 2;
    k = Room_AreaAt_80079858(sp->cam.vx, sp->cam.vy + 0x1F4, sp->cam.vz) >> 12;
    if ((D_800E69C8_camRadarView == 1 && k != 0) || (D_800EC310_playerStateFlags & 0xF0) == 0xC0 || ((D_800EC310_playerStateFlags & 0xF0) == 0x40 && k != 0)) {
        lim = -0x80D;
    } else {
        lim = -0xA0D;
    }

    D_8013FEE8_rainWind.z.s = -3;
    D_8013FEE8_rainWind.x.s = -3;
    sp->seed0 = D_800AE9D0_rand1;
    sp->seed1 = D_800AE9D2_rand2;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    i = 0xE5;
    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    d = D_8013F7B8_rainDrops;
    for (; i >= 0; i--, d++) {
        if (d->flag == 0) {
            d->flag = 1;
            r0 = sp->seed0 * 5 + 1;
            r1 = sp->seed1 * 5 + 1;
            sp->seed0 = r0;
            sp->seed1 = r1;
            d->x = (((r0 >> 8) - 0x80) << 4) + (((r1 >> 8) - 0x80) << 2);
            r0 = sp->seed0 * 5 + 1;
            r1 = sp->seed1 * 5 + 1;
            sp->seed0 = r0;
            sp->seed1 = r1;
            d->z = (((r0 >> 8) - 0x80) << 4) + (((r1 >> 8) - 0x80) << 2);
            d->y = -0x258;
            r0 = sp->seed0 * 5 + 1;
            sp->seed0 = r0;
            d->speed = ((r0 >> 8) & 0x3F) + 0x80;
        }

        if (d->flag == 1) {
            d->x += wx;
            d->y += d->speed;
            d->z += wz;

            if (lim < sp->cam.vy + d->y) {
                if ((u16)(d->x + 0x3FF) < 0x7FF && d->z >= -0x3FF && d->z < 0x400) {
                    d->y = lim - sp->cam.vy;
                    d->flag = 2;
                    sp->seed0 = sp->seed0 * 5 + 1;
                    sp->seed1 = sp->seed1 * 5 + 1;
                } else {
                    d->flag = 0;
                    continue;
                }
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
        if ((u32)(sp->sx + 0xC0) < 0x301 && sp->otz > 0 && sp->otz < 0x800) {
            f = d->flag;
            if (f == 1) {
                LineG2M *l = (LineG2M *)p;
                sp->pos.vx -= wx;
                sp->pos.vy -= (d->speed * 3) >> 1;
                sp->pos.vz -= wz;
                gte_ldv0(&sp->pos);
                gte_rtps();
                gte_stsxy(&sp->sxy2);
                l->tag.len = 5;
                l->mode = 0xE100027C;
                l->rgb0 = 0x53FEB446;
                l->xy0 = sp->sxy;
                l->rgb1 = 0x5A3C28;
                l->xy1 = sp->sxy2;
                l->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)l;
                p = (PolyFT4 *)(l + 1);
            } else if (f >= 5) {
kill:
                d->flag = 0;
            } else {
                d->flag = (u8)d->flag + 1;
                w = 0xA40 / sp->otz;
                h = 0x7B0 / sp->otz;
                p->tag.len = 9;
                p->code = 0x2F000000;
                p->xy0 = ((sp->sy - w) << 16) | ((sp->sx - h) & 0xFFFF);
                p->xy1 = ((sp->sy - w) << 16) | ((sp->sx + h) & 0xFFFF);
                p->xy2 = (sp->sy << 16) | ((sp->sx - h) & 0xFFFF);
                p->xy3 = (sp->sy << 16) | ((sp->sx + h) & 0xFFFF);
                p->uv0 = ((d->flag << 11) + 0x800) | 0x7CAC00B0;
                p->uv1 = ((d->flag << 11) + 0x800) | 0x7C00BF;
                p->uv2 = ((d->flag * 0x800) + 0xF00) | 0xB0;
                p->uv3 = ((d->flag * 0x800) + 0xF00) | 0xBF;
                p->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)p;
                p++;
            }
        } else {
            // off screen: shares the f >= 5 branch's d->flag = 0, which sits between the
            // other two branches; a separate d->flag = 0 here moves it; needed for the byte match
            goto kill;
        }
    }

    D_800EC410_game.prim = (u8 *)p;
    D_800AE9D0_rand1 = sp->seed0;
    D_800AE9D2_rand2 = sp->seed1;
    return 0;
}
