#include "ctx.h"

typedef struct {
    u8 pad0[0x2C54];
    s32 data;                           // caption data: count list, text at +9 (0 = none)
    s8 *listPtr;                        // cursor into the count list (-1 = end); mode 0 reveals that many glyphs, mode 1 highlights them
    u8 mode;                            // 0 reveal, 1 highlight (Banana_CaptionSetMode_80106BA0)
    u8 shown;                           // glyphs revealed so far
    u8 highlighted;                     // glyphs recoloured so far
    u8 glyphCount;                      // glyphs in the text
    s8 timer;                           // frames to the next list step (0x30 reload)
} Obj;

extern u16 D_80118CEC_captionHighlightColor;
extern void Banana_CaptionHighlight_80106A50(Obj *, u16);

s32 Banana_CaptionUpdate_80106BC8(Obj *o) {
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
