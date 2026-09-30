#include "ctx.h"

typedef struct FT4 {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad2;
    s32 xy3;
    u8 u3, v3;
    u16 pad3;
} FT4;

typedef struct Tile {
    u32 addr : 24;
    u32 len : 8;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    s16 w;
    s16 h;
} Tile;

typedef struct DrMode {
    u32 tag;
    u32 code[2];
} DrMode;

typedef struct UV {
    u8 u;
    u8 v;
} UV;

typedef union UVW {
    s16 w;
    UV b;
} UVW;

typedef struct TexUV {
    u16 tpage;
    u16 clut;
    u8 pad4[4];
    UVW uv[4];
} TexUV;

typedef struct Obj {
    s16 unk0;
    u8 pad2[0x46];
    s16 unk48;
    u8 pad4A[2];
    s32 unk4C;
    s32 unk50;
    u8 pad54[0x32E - 0x54];
    s16 unk32E;
    u8 pad330[0x36A - 0x330];
    s16 unk36A;
    s16 unk36C;
    u8 pad36E[0x3A0 - 0x36E];
    u16 unk3A0;
    u8 pad3A2[0x3B0 - 0x3A2];
    s32 unk3B0;
    s16 unk3B4;
    u8 pad3B6[6];
    s16 unk3BC;
    u8 pad3BE[2];
    FT4 ft4[2][8];
    DrMode dm[2][4];
    FT4 ft4b[2][2];
    DrMode dm2[2][2];
    u8 pad770[0x18];
    Tile tile[5][2];
} Obj;

#define setRGB0(p, r, g, b) ((p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b))

extern TexUV D_80135F20;
extern TexUV D_80135F00;
extern void func_8011C468(DrMode *, s32, s32, s32, s32);

#define setlen(p, l) ((p)->len = (l))
#define setcode(p, c) ((p)->code = (c))

void Boxing_InitBoxerPrims_80104FF0(Obj *obj) {
    s16 i;
    s16 j;
    TexUV *t;
    u8 unused[8];

    obj->unk0 = 0x80;
    obj->unk48 = 0;
    obj->unk50 = 0x4000;
    obj->unk4C = 0x4000;
    obj->unk36C = 0;
    obj->unk36A = 0;
    obj->unk32E = 0;
    obj->unk3B0 = 0;
    obj->unk3B4 = 0;
    obj->unk3BC = 0;
    for (i = 0; i < 2; i++) {
        t = &D_80135F20;
        for (j = 0; j < 8; j++) {
            obj->ft4[i][j].code = 0x2E;
            obj->ft4[i][j].tag = 0x09000000;
            setRGB0(&obj->ft4[i][j], 0x50, 0x50, 0x50);
            { s32 w0 = t->uv[0].w;
            s32 w1 = (s16)((((t->uv[0].b.v + t->uv[3].b.v) << 7) & 0xFF00) | ((u32)(t->uv[0].b.u + t->uv[3].b.u) >> 1));
            *(s32 *)&obj->ft4[i][j].u0 = w0;
            *(s32 *)&obj->ft4[i][j].u1 = w1; }
            *(s32 *)&obj->ft4[i][j].u3 = t->uv[3].w;
            if (!(j & 1)) {
                *(s32 *)&obj->ft4[i][j].u2 = t->uv[1].w;
            } else {
                *(s32 *)&obj->ft4[i][j].u2 = t->uv[2].w;
            }
            obj->ft4[i][j].tpage = t->tpage;
            obj->ft4[i][j].clut = t->clut;
        }
        for (j = 0; j < 4; j++) {
            func_8011C468(&obj->dm[i][j], 0, 1, 0x15, 0);
        }
        t = &D_80135F00;
        for (j = 0; j < 2; j++) {
            ((u8 *)&obj->ft4b[i][j].tag)[3] = 9;
            *(u16 *)&obj->ft4b[i][j].u0 = t->uv[0].w;
            *(u16 *)&obj->ft4b[i][j].u1 = t->uv[1].w;
            *(u16 *)&obj->ft4b[i][j].u2 = t->uv[2].w;
            *(u16 *)&obj->ft4b[i][j].u3 = t->uv[3].w;
            obj->ft4b[i][j].clut = t->clut + obj->unk3A0;
            obj->ft4b[i][j].tpage = t->tpage;
            func_8011C468(&obj->dm2[i][j], 0, 1, 0x15, 0);
        }
    }
    for (i = 0; i < 2; i++) {
        setlen(&obj->tile[0][i], 3);
        setcode(&obj->tile[0][i], 0x60);
        obj->tile[0][i].y0 = 0xE8;
        obj->tile[0][i].h = 6;
        obj->tile[1][i] = obj->tile[0][i];
        obj->tile[2][i] = obj->tile[1][i];
        obj->tile[3][i] = obj->tile[2][i];
        obj->tile[4][i] = obj->tile[3][i];
        obj->tile[4][i].w = 1;
        obj->tile[3][i].w = 1;
        setRGB0(&obj->tile[0][i], 0xF0, 0xFF, 0x40);
        setRGB0(&obj->tile[1][i], 0xE0, 0x40, 0);
        setRGB0(&obj->tile[2][i], 0xC8, 0, 0);
    }
}
