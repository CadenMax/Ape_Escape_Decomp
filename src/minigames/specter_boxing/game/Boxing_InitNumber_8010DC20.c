#include "ctx.h"

typedef struct {
    u16 tpage;                          // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                           // clut id of the TIM (D_80135D58_timClut)
    u8 pad4[0xC];
} Tex;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    s16 val;
    u8 d[4];
    u8 pad6[2];
    Sprt spr[2][8];
} Num;

extern s16 D_80135C34_digitDivisors[4];
extern Tex D_80135EA0_textures[];

void Boxing_InitNumber_8010DC20(Num *n, s16 v) {
    s16 i;
    s16 j;

    n->val = v;

    for (i = 0; i < 4; i++) {
        n->d[i] = v / D_80135C34_digitDivisors[i];
        v = v % D_80135C34_digitDivisors[i];
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            n->spr[i][j].code = 0x65;
            n->spr[i][j].tag = 0x04000000;
            n->spr[i][j].clut = D_80135EA0_textures[15].clut;
            n->spr[i][j].w = 0xC;
            n->spr[i][j].h = 0x10;
        }
    }
}
