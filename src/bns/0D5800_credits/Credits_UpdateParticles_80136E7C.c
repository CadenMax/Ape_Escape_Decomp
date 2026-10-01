#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 rgbc;
    u32 xy0;
    u32 uvc0;
    u32 xy1;
    u32 uvt1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} FT4;

typedef struct {
    P_TAG ot[4126];
} GfxBuf;

typedef struct {
    s16 x;
    s16 y;
    u8 active;
    u8 size;
    s8 dx;
    s8 dy;
    u8 bright;
    u8 pad[3];
} Snow;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern Snow D_801380E8_particles[];
extern u16 D_801380B0_particleCluts[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void Credits_UpdateParticles_80136E7C(void) {
    s32 i;
    s32 j;
    s32 cy;
    s16 cx;
    GfxBuf *b2;
    Snow *p;
    FT4 *prim;
    GfxBuf *b;
    s16 w;
    s16 h;
    s32 t;

    i = 0x5F;
    p = D_801380E8_particles;
    do {
        if (p->active == 0) {
            if ((RND() >> 8) & 3) {
                goto next;
            }
            p->active = (RND() >> 8) & 7;
            p->x = ((RND() >> 7) & 0x1FE) + 0x40;
            p->y = -0x40;
            p->dx = 0xFF - ((RND() >> 8) & 7);
            p->dy = ((RND() >> 8) & 0xF) + 2;
            p->size = ((RND() >> 8) & 0x3F) + 4;
            p->bright = ((RND() >> 8) & 0x1F) + 8;
        }
        p->x += p->dx;
        p->y += p->dy;
        if (p->x < -0x20 - p->size || p->y >= 0x121) {
            p->active = 0;
        }
    next:
        i--;
        p++;
    } while (i >= 0);

    i = 0x5F;
    p = D_801380E8_particles;
    prim = D_800EC410_game.prim;
    b = (GfxBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    do {
        if (p->active != 0) {
            w = p->size;
            h = (u32)((p->size * 285) << 8) / 92160;
            prim->len = 9;
            prim->rgbc = (p->bright << 16) | (p->bright << 8) | p->bright | 0x2E000000;
            prim->xy0 = (p->y << 16) | (p->x & 0xFFFF);
            prim->xy1 = (p->y << 16) | ((p->x + w) & 0xFFFF);
            prim->xy2 = ((p->y + h) << 16) | (p->x & 0xFFFF);
            prim->xy3 = ((p->y + h) << 16) | ((p->x + w) & 0xFFFF);
            prim->uvc0 = D_801380B0_particleCluts[p->active] << 16;
            prim->uvt1 = 0x3B003F;
            prim->uv2 = 0x3F00;
            prim->uv3 = 0x3F3F;
            prim->addr = b->ot[0xFF0].addr;
            b->ot[0xFF0].addr = (u32)prim;
            prim++;
        }
        i--;
        p++;
    } while (i >= 0);
    D_800EC410_game.prim = prim;

    if (D_800EC410_game.gameMode == 0x1E) {
        t = D_800EC410_game.frame & 0x1F;
        if (t >= 0x10) {
            t = 0x1F - t;
        }
        t = t / 2 + 0x40;
        cy = 0x80;
        h = (u32)((t * 285) << 8) / 92160;
        j = D_800EC410_game.bufIdx;
        prim->len = 9;
        prim->rgbc = 0x2F000000;
        prim->uvc0 = 0x7E2D80C0;
        prim->uvt1 = 0x7B80FF;
        prim->uv2 = 0xBFC0;
        prim->uv3 = 0xBFFF;
        cx = 0x60;
        prim->xy0 = ((cy - h) << 16) | ((cx - (s16)t) & 0xFFFF);
        prim->xy1 = ((cy - h) << 16) | (((s16)t + cx) & 0xFFFF);
        prim->xy2 = ((h + cy) << 16) | ((cx - (s16)t) & 0xFFFF);
        prim->xy3 = ((h + cy) << 16) | (((s16)t + cx) & 0xFFFF);
        b2 = (GfxBuf *)D_800EC410_game.db[j].ot;
        prim->addr = b2->ot[0xFF0].addr;
        b2->ot[0xFF0].addr = (u32)prim;
        D_800EC410_game.prim = prim + 1;
    }
}
