#include "ctx.h"

typedef struct Struct801069D8 {
    u8 unk0[0x2C2C];
    u8 text[0x28];                      // Shift-JIS caption text copy
    s32 data;                           // caption data: count list, text at +9 (0 = none)
    s32 listPtr;                        // cursor into the count list (-1 = end); mode 0 reveals that many glyphs, mode 1 highlights them
    u8 mode;                            // 0 reveal, 1 highlight (Banana_CaptionSetMode_80106BA0)
    u8 shown;                           // glyphs revealed so far
    u8 highlighted;                     // glyphs recoloured so far
    u8 glyphCount;                      // glyphs in the text
    u8 timer;                           // frames to the next list step (0x30 reload)
} Struct801069D8;

extern void func_80107880(void *, s32);
extern u32 func_801078D0(void *);
extern void Banana_CaptionLayout_80106920(Struct801069D8 *);
extern void Banana_CaptionBuildGlyphs_80106DF0(Struct801069D8 *);

void Banana_CaptionSetText_801069D8(Struct801069D8 *self, s32 text) {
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
