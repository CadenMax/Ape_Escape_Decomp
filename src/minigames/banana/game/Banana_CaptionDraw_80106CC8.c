#include "ctx.h"
#include "banana.h"

extern void Banana_DispAddPrim_8010141C(BananaDisp *, void *, s32);

void Banana_CaptionDraw_80106CC8(BananaCaption *self, BananaDisp *disp) {
    s32 i;
    s32 j;

    // goto end: leaving each loop by goto keeps its exit test at the top (a for condition or a break gets the
    // test rotated to the bottom); needed for the byte match
    switch (self->mode) {
    case 0:
        for (i = 0; ; i++) {
            if (i >= self->shown) goto end;
            Banana_DispAddPrim_8010141C(disp, &self->glyphs[disp->bufIndex][i], 0);
        }
    case 1:
        for (j = 0; ; j++) {
            if (j >= self->glyphCount) goto end;
            Banana_DispAddPrim_8010141C(disp, &self->glyphs[disp->bufIndex][j], 0);
        }
    }
end:
    Banana_DispAddPrim_8010141C(disp, &self->bg[disp->bufIndex], 0);
}
