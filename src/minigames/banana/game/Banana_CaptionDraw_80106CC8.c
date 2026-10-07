#include "ctx.h"

typedef struct {
    u8 data[0x28];
} Prim28;

typedef struct {
    u8 data[0x18];
} Hdr18;

typedef struct {
    Prim28 p[17];
    u8 pad[0x2F8 - 17 * 0x28];
} Row;

typedef struct {
    Hdr18 hdr[2];
    Row rows[2];
    u8 pad[0x2C5C - 0x30 - 0x2F8 * 2];
    u8 mode;                            // 0 reveal, 1 highlight (Banana_CaptionSetMode_80106BA0)
    u8 shown;                           // glyphs revealed so far
    u8 highlighted;                     // glyphs recoloured so far
    u8 glyphCount;                      // glyphs in the text
} Obj;

typedef struct {
    u8 pad[0x84];
    u8 bufIndex;                        // display double-buffer index (Banana_Disp* +0x84)
} Ctx;

extern void Banana_DispAddPrim_8010141C(Ctx *, void *, s32);

void Banana_CaptionDraw_80106CC8(Obj *self, Ctx *disp) {
    s32 i;
    s32 j;

    // goto end: leaving each loop by goto keeps its exit test at the top (a for condition or a break gets the
    // test rotated to the bottom); needed for the byte match
    switch (self->mode) {
    case 0:
        for (i = 0; ; i++) {
            if (i >= self->shown) goto end;
            Banana_DispAddPrim_8010141C(disp, &self->rows[disp->bufIndex].p[i], 0);
        }
    case 1:
        for (j = 0; ; j++) {
            if (j >= self->glyphCount) goto end;
            Banana_DispAddPrim_8010141C(disp, &self->rows[disp->bufIndex].p[j], 0);
        }
    }
end:
    Banana_DispAddPrim_8010141C(disp, &self->hdr[disp->bufIndex], 0);
}
