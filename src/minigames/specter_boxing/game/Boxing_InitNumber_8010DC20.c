#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80135C34_digitDivisors[4] = { 1000, 100, 10, 1 };

void Boxing_InitNumber_8010DC20(BoxingNumber *n, s16 v) {
    s16 i;
    s16 j;

    n->val = v;

    for (i = 0; i < 4; i++) {
        n->d[i] = v / D_80135C34_digitDivisors[i];
        v = v % D_80135C34_digitDivisors[i];
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            n->spr[i][j].code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
            n->spr[i][j].tag = 0x04000000;
            n->spr[i][j].clut = D_80135EA0_textures[15].clut;
            n->spr[i][j].w = 0xC;
            n->spr[i][j].h = 0x10;
        }
    }
}
