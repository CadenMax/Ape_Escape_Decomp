#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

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
    Tag tag;
    u32 code;
    u32 pad;
} DrMode;

typedef struct {
    u16 clut;
    u8 u0;
    u8 v0;
    u8 du;
    u8 dv;
} GlowTex;

typedef struct {
    MATRIX m;
    SVECTOR v;
    s32 otz;
    s32 opz;
    s32 sxy[144];
} Scr;

extern Game D_800EC410_game;
extern PolyFT4 *D_800EC414_gamePrim;
extern s32 D_800EC41C_gameBufIdx;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AE920_identityMatrix;
extern GlowTex D_800B1C24_sphereTextures[];
extern void RotMatrixY(s32, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 rcos(s32);
extern s32 rsin(s32);

// Draws a textured sphere (the D_800F50D0_glows glows, Player_Draw and stage-module bosses / zakos): a 12x12 lat/long sphere of scale around pos, spun about Y with the frame counter and projected through the GTE,
// then (kind & 0x100 clear) a textured shell of FT4s at its depth and (kind & 0x200) a back-facing
// shell between two GPU 0xE6 (mask-bit) command packets. kind & 0xFF indexes D_800B1C24_sphereTextures for the texture.
void Effect_DrawTexturedSphere_8006E614(SVECTOR *pos, u32 scale, s32 kind, u32 color) {
    Scr *scr = (Scr *)0x1F800000;
    s32 *sxy;
    s32 i, j, n;
    s32 angle, cosA;
    PolyFT4 *p;
    Tag *ot;
    u16 clut;
    u16 u0, v0;
    u8 du;
    u8 dv;
    u8 v, nv;
    u8 u;
    u8 nu;
    s32 k, m;

    scr->m = D_800AE920_identityMatrix;
    scr->m.m[2][2] = scale;
    scr->m.m[1][1] = scale;
    scr->m.m[0][0] = scale;
    RotMatrixY(-((D_800EC410_game.frame << 6) & 0xFFF), &scr->m);
    scr->m.t[0] = pos->vx;
    scr->m.t[1] = pos->vy;
    scr->m.t[2] = pos->vz;
    CompMatrix(&D_800E7980_viewMatrix, &scr->m, &scr->m);
    SetRotMatrix(&scr->m);
    SetTransMatrix(&scr->m);
    sxy = scr->sxy;

    for (i = 0; i < 12; i++) {
        angle = (i << 11) / 11 - 0x400;
        cosA = rcos(angle);
        scr->v.vy = rsin(angle);

        for (j = 0; j < 12; j++) {
            angle = (j << 12) / 11;
            scr->v.vx = rcos(angle) * cosA / 4096;
            scr->v.vz = rsin(angle) * cosA / 4096;
            gte_ldv0(&scr->v);
            gte_rtps();
            gte_stsxy(sxy);
            sxy++;
        }
    }

    gte_stszotz(&scr->otz);
    scr->otz -= scale >> 2;
    if (scr->otz <= 0) {
        scr->otz = 1;
    }

    if (scr->otz >= 0x800) {
        return;
    }

    clut = D_800B1C24_sphereTextures[kind & 0xFF].clut;
    u0 = D_800B1C24_sphereTextures[kind & 0xFF].u0;
    v0 = D_800B1C24_sphereTextures[kind & 0xFF].v0;
    du = D_800B1C24_sphereTextures[kind & 0xFF].du;
    dv = D_800B1C24_sphereTextures[kind & 0xFF].dv;
    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    if (!(kind & 0x100)) {
        k = 0;
        v = v0;

        for (i = 0; i < 0x84; i += 12) {
            k++;
            nv = v0 + dv * k / 11;
            u = u0;
            m = 0;

            for (j = i; j < i + 12; j++) {
                n = j + 1;
                if (n >= i + 12) {
                    n = i;
                }

                gte_ldsxy3(scr->sxy[j], scr->sxy[n], scr->sxy[j + 12]);
                gte_nclip();
                gte_stopz(&scr->opz);
                m++;
                nu = (u8)u0 + du * m / 11;
                p->tag.len = 9;
                p->c0 = color | 0x2E000000;
                p->xy0 = scr->sxy[j];
                p->xy1 = scr->sxy[n];
                p->xy2 = scr->sxy[j + 12];
                p->xy3 = scr->sxy[n + 12];
                p->uv0 = (v << 8) | u | (clut << 16);
                p->uv1 = (v << 8) | ((u8)nu - 1) | 0x3C0000;
                p->uv2 = u | ((nv - 1) << 8);
                p->uv3 = ((nv - 1) << 8) | ((u8)nu - 1);
                p->tag.addr = ot[scr->otz].addr;
                ot[scr->otz].addr = (u32)p;
                p++;
                u = nu;
            }

            v = nv;
        }
    }

    if (kind & 0x200) {
        DrMode *d;
        u8 r2;
        u16 tpage;

        if (D_800EC41C_gameBufIdx != 0) {
            tpage = 0x112;
        } else {
            tpage = 0x102;
        }

        r2 = 0;
        d = (DrMode *)p;
        d->tag.len = 2;
        d->code = 0xE6000000;
        d->pad = 0;
        d->tag.addr = ot[1].addr;
        ot[1].addr = (u32)d;
        p = (PolyFT4 *)(d + 1);

        for (i = 0; i < 0x84; r2 += 0x15, i += 12) {
            for (m = 0, j = i; j < i + 12; m += 0x15, j++) {
                n = j + 1;
                if (n >= i + 12) {
                    n = i;
                }

                gte_ldsxy3(scr->sxy[j], scr->sxy[n], scr->sxy[j + 12]);
                gte_nclip();
                gte_stopz(&scr->opz);

                if (scr->opz < 0) {
                    p->tag.len = 9;
                    p->c0 = 0x2F000000;
                    p->xy0 = scr->sxy[j];
                    p->xy1 = scr->sxy[n];
                    p->xy2 = scr->sxy[j + 12];
                    p->xy3 = scr->sxy[n + 12];
                    p->uv0 = (r2 << 8) | (u8)m;
                    p->uv1 = (r2 << 8) | ((u8)m + 0x14) | (tpage << 16);
                    p->uv2 = (u8)m | ((r2 + 0x14) << 8);
                    p->uv3 = ((r2 + 0x14) << 8) | ((u8)m + 0x14);
                    p->tag.addr = ot[1].addr;
                    ot[1].addr = (u32)p;
                    p++;
                }
            }
        }

        d = (DrMode *)p;
        d->tag.len = 2;
        d->code = 0xE6000001;
        d->pad = 0;
        d->tag.addr = ot[1].addr;
        ot[1].addr = (u32)d;
        p = (PolyFT4 *)(d + 1);
    }

    D_800EC414_gamePrim = p;
}
