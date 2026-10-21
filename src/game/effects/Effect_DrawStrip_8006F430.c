#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    Tag tag;
    u32 c0;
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
    u16 clut;
    u16 tpage;
    u8 u0;
    u8 v0;
    u8 du;
    u8 dv;
} TexInfo;

typedef struct {
    s16 x0, y0, x1, y1;
} Edge;

typedef struct {
    SVECTOR d;
    s32 sxy;
    s32 otz[16];
    s32 w[16];
    s16 sx[16];
    s16 sy[16];
    Edge e[16];
} Scr;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);

// Draws a textured ribbon through n (max 16) projected points, k * 164 / otz pixels to each side of the line. Callers include Effect_DrawBolt_8006F2D4, Effect_UpdateZigzags_80070DF4, Effects_Update_80069C4C, Projectiles_Move_80084D64, RCCar_DrawSignal_8006D0A4 and the Specter Land bosses' beams, zaps and missile trails.
void Effect_DrawStrip_8006F430(SVECTOR *v, s32 n, TexInfo *tex, s32 k) {
    Scr *scr = (Scr *)0x1F800000;
    s32 prev;
    s32 i;
    s32 *pw;
    s16 *pe;
    s16 *sx;
    s16 *sy;
    s32 z;
    s16 a;
    s16 b;
    PolyFT4 *p;
    Tag *ot;
    u32 u0;
    u8 u;
    u8 nu;
    u32 vv;
    u16 du;
    u8 dv;
    u32 clut, tpage;

    if (n < 2) {
        return;
    }

    if (n > 16) {
        n = 16;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    k *= 164;
    {
    SVECTOR *vp;
    s32 *oz = scr->otz;
    s16 *sx = scr->sx;
    s16 *sy = scr->sy;
    prev = 0;

    for (i = n, vp = v; i > 0; i--, vp++) {
        gte_ldv0(vp);
        gte_rtps();
        gte_stsxy(&scr->sxy);

        if (scr->sxy == prev) {
            n--;
            if (n < 2) {
                return;
            }
        } else {
            *sx++ = scr->sxy;
            *sy++ = scr->sxy >> 16;
            gte_stszotz(oz);
            oz++;
        }

        prev = scr->sxy;
    }
    }

    {
    s32 *pz = scr->otz;
    s32 *pw = scr->w;
    s16 *sx = scr->sx;
    s16 *sy = scr->sy;
    for (i = 0; i < n; i++, sx++, sy++, pw++, pz++) {
        z = *pz;
        if (z >= 0x1000) {
            return;
        }

        if ((u16)(*sx + 0x20) >= 0x1C1 || *sy < -0x20 || *sy > 0x120 || z < 2) {
            *pw = 0;
        } else {
            *pw = k / z;
        }
    }
    }

    sx = scr->sx;
    sy = scr->sy;
    scr->d.vz = 0;
    scr->d.vx = sx[1] - sx[0];
    scr->d.vy = sy[1] - sy[0];
    VectorNormalSS(&scr->d, &scr->d);
    pw = scr->w;
    a = scr->d.vy * *pw >> 12;
    b = scr->d.vx * *pw >> 12;
    pw++;
    pe = &scr->e[0].x0;
    *pe++ = *sx - a;
    *pe++ = *sy + b;
    *pe++ = *sx + a;
    *pe++ = *sy - b;

    if (n >= 3) {
        for (i = 0; i < n - 2; i++) {
            scr->d.vx = sx[2] - sx[0];
            scr->d.vy = sy[2] - sy[0];

            if (VectorNormalSS(&scr->d, &scr->d) == 0) {
                scr->d.vx = sx[2] - sx[1];
                scr->d.vy = sy[2] - sy[1];
                VectorNormalSS(&scr->d, &scr->d);
            }

            a = scr->d.vy * *pw >> 12;
            b = scr->d.vx * *pw >> 12;
            sx++;
            sy++;
            pw++;
            *pe++ = *sx - a;
            *pe++ = *sy + b;
            *pe++ = *sx + a;
            *pe++ = *sy - b;
        }
    }

    scr->d.vx = sx[1] - *sx;
    scr->d.vy = sy[1] - *sy;
    VectorNormalSS(&scr->d, &scr->d);
    a = scr->d.vy * *pw >> 12;
    b = scr->d.vx * *pw >> 12;
    sx++;
    sy++;
    *pe++ = *sx - a;
    *pe++ = *sy + b;
    *pe++ = *sx + a;
    *pe++ = *sy - b;
    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    u0 = tex->u0;
    vv = tex->v0;
    du = tex->du;
    dv = tex->dv;
    clut = tex->clut;
    tpage = tex->tpage;
    u = u0;
    {
    Edge *q = scr->e;
    s32 *pw = scr->w;
    s32 *pz = scr->otz;
    for (i = 0; i < n - 1; i++, q++, pw++, pz++) {
        if (*pw != 0) {
            nu = u0 + (i + 1) * du / (n - 1);
            p->tag.len = 9;
            p->c0 = 0x2F000000;
            p->xy0 = *(u32 *)&q[0].x0;
            p->xy1 = *(u32 *)&q[1].x0;
            p->xy2 = *(u32 *)&q[0].x1;
            p->xy3 = *(u32 *)&q[1].x1;
            p->uv0 = (vv << 8) | (u & 0xFF) | (clut << 16);
            p->uv1 = (vv << 8) | (nu & 0xFF) | (tpage << 16);
            p->uv2 = (u8)u | ((vv + dv) << 8);
            p->uv3 = (u8)nu | ((vv + dv) << 8);
            p->tag.addr = ot[*pz].addr;
            ot[*pz].addr = (u32)p;
            p++;
            u = nu;
        }
    }
    }

    D_800EC410_game.prim = (u8 *)p;
}
