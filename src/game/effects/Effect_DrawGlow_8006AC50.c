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
    SVECTOR v;
    s32 c;
    s32 s;
    s32 otz;
    s32 sxy;
} Scr;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u16 D_800B1970_glowCluts[];
extern MATRIX D_800E7980_viewMatrix;
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 rcos(s32);
extern s32 rsin(s32);

// Draws screen-aligned textured quads 0xD6 above pos (y grows down): 1 layer, or 4 when flag is set and the camera eye is within 0x335 of pos vertically; each layer is a pair of quads offset to either side along a direction that turns with the frame counter, randomly sized and tinted by mode (0 blue, 1 yellow-orange, 2 red). Callers: Title_DrawScene, Monkey_UpdateLamp_80039C58 and zako types 0x10/0x1B/0x30/0x42 in stage modules.
void Effect_DrawGlow_8006AC50(SVECTOR *pos, s32 mode, s32 flag) {
    Scr *scr = (Scr *)0x1F800000;
    PolyFT4 *p;
    Tag *ot;
    Game *gc;
    s32 n, i, j;
    s32 a;
    s32 d;
    u32 z;
    u16 sx;
    s16 sy;
    s32 sz, w, h;
    s32 dx, dy;
    u32 r, g, b;
    u32 r4, ra, rb; s16 r5;
    u16 *uvt;
    u32 x0, x1, y0, y1, xy0, xy1, xy2, xy3;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    gc = &D_800EC410_game;
    a = (gc->frame & 0xF) << 8;
    scr->c = rcos(a) * 48 >> 12;
    scr->s = rsin(a) * 48 >> 12;

    if (!flag || ((pos->vy - gc->cameraEye.vy) >= 0 ? (pos->vy - gc->cameraEye.vy) : (gc->cameraEye.vy - pos->vy)) >= 0x335) {
        n = 1;
    } else {
        n = 4;
    }

    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 0; i < n; i++) {
        for (j = -1; j < 2; j += 2) {
            scr->v.vx = pos->vx + scr->c * i * j;
            scr->v.vy = pos->vy - 0xD6;
            scr->v.vz = pos->vz + scr->s * i * j;
            gte_ldv0(&scr->v);
            gte_rtps();
            gte_stsxy(&scr->sxy);
            gte_stszotz(&scr->otz);
            sy = scr->sxy >> 16;
            sx = scr->sxy;
            if ((u32)(scr->otz - 1) < 0xFFF && (u16)(sx + 0x20) < 0x1C1 && sy >= -0x20 && sy < 0x121) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                sz = i * 4 + (s16)(((D_800AE9D0_rand1 >> 8) & 7) + 6);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                w = sz + ((D_800AE9D0_rand1 >> 8) & 0xF) * i / 4;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                h = sz + ((D_800AE9D0_rand1 >> 8) & 0xF) * i / 4;
                dx = (u32)(h * 23930880) / 92160 / scr->otz;
                dy = (u32)(w * 328) / scr->otz;
                r4 = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r4;
                r4 >>= 8;
                r5 = D_800AE9D2_rand2 * 5 + 1;
                xy0 = ((sy - (s16)dx) << 16) | (((s16)sx - (s16)dy) & 0xFFFF);
                xy1 = ((sy - (s16)dx) << 16) | ((s16)sx + (s16)dy);
                xy2 = ((sy + (s16)dx) << 16) | (((s16)sx - (s16)dy) & 0xFFFF);
                xy3 = ((sy + (s16)dx) << 16) | ((s16)sx + (s16)dy);
                D_800AE9D2_rand2 = r5;
                r5 >>= 8;
                rb = r5 & 0x1F;
                ra = r4 & 0x1F;

                switch (mode) {
                case 0:
                default:
                    r = 0x18;
                    g = rb + 0x18;
                    b = ra + 0x40;
                    break;
                case 1:
                    r = ra + 0x28;
                    g = rb + 0x20;
                    b = 0x10;
                    break;
                case 2:
                    r = ra + 0x38;
                    g = 0x14;
                    b = (rb >> 1) + 8;
                    break;
                }

                if (n >= 2) {
                    r = (r >> 2) + ((r * (n - i + 1)) >> 2);
                    g = (g >> 2) + ((g * (n - i + 1)) >> 2);
                    b = (b >> 2) + ((b * (n - i + 1)) >> 2);
                }

                p->tag.len = 9;
                p->c0 = (b << 16) | (g << 8) | r | 0x2E000000;
                p->xy0 = xy0;
                p->xy1 = xy1;
                p->xy2 = xy2;
                p->xy3 = xy3;
                p->uv0 = D_800B1970_glowCluts[(i & 3) == 2] << 16;
                p->uv1 = 0x3B003F;
                p->uv2 = 0x3F00;
                p->uv3 = 0x3F3F;
                p->tag.addr = ot[scr->otz].addr;
                ot[scr->otz].addr = (u32)p;
                p++;
            }
        }
    }

    D_800EC410_game.prim = (u8 *)p;
}
