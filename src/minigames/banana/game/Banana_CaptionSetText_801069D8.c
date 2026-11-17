#include "ctx.h"
#include "banana.h"

void Banana_CaptionSetText_801069D8(BananaCaption *self, s8 *text) {
    void *buf;

    if (text != 0) {
        buf = self->text;
        self->data = text;
        self->listPtr = text;
        strcpy(buf, text + 9);
        self->glyphCount = strlen(buf) >> 1;
        Banana_CaptionLayout_80106920(self);
        Banana_CaptionBuildGlyphs_80106DF0(self);
        self->mode = BANANA_CAPTION_REVEAL;
        self->shown = 0;
        self->highlighted = 0;
        self->timer = 0;
    }
}
