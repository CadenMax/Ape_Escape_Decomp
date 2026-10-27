#include "ctx.h"
#include "banana.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u16 D_80118CEC_captionHighlightColor;

s32 Banana_CaptionUpdate_80106BC8(BananaCaption *o) {
    if (o->data == 0) {
        return 0;
    }

    switch (o->mode) {
    default:
        return 1;
    case 0:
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
    case 1:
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
