#include "ctx.h"
#include "banana.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
u16 D_80118CEC_captionHighlightColor = 0x211F;

s32 Banana_CaptionUpdate_80106BC8(BananaCaption *o) {
    if (o->data == 0) {
        return 0;
    }

    switch (o->mode) {
    default:
        return 1;
    case BANANA_CAPTION_REVEAL:
        if (--o->timer > 0) {
            return 1;
        }

        if (*o->listPtr == -1) {
            return 0;
        }

        o->timer = 0x30;
        o->shown += *o->listPtr;
        o->listPtr++;
        break;
    case BANANA_CAPTION_HIGHLIGHT:
        if (--o->timer > 0) {
            return 1;
        }

        if (*o->listPtr == -1) {
            o->data = 0;
            o->glyphCount = 0;
            return 0;
        }

        Banana_CaptionHighlight_80106A50(o, D_80118CEC_captionHighlightColor);
        break;
    }

    return 1;
}
