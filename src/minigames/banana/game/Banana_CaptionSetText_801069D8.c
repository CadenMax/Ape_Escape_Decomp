#include "ctx.h"
#include "banana.h"

extern void func_80107880(void *, void *);
extern u32 func_801078D0(void *);
extern void Banana_CaptionLayout_80106920(BananaCaption *);
extern void Banana_CaptionBuildGlyphs_80106DF0(BananaCaption *);

void Banana_CaptionSetText_801069D8(BananaCaption *self, s8 *text) {
    void *buf;

    if (text != 0) {
        buf = self->text;
        self->data = text;
        self->listPtr = text;
        func_80107880(buf, text + 9);
        self->glyphCount = func_801078D0(buf) >> 1;
        Banana_CaptionLayout_80106920(self);
        Banana_CaptionBuildGlyphs_80106DF0(self);
        self->mode = 0;
        self->shown = 0;
        self->highlighted = 0;
        self->timer = 0;
    }
}
