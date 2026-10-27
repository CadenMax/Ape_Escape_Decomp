// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_strcpy
#define DECLARES_strlen
#include "ctx.h"
#include "banana.h"

// Declared as taking 2 arguments (Sony's declaration in libc.h: char *strcpy()): the shipped code in this file needs
// it.
extern char *strcpy(void *, void *);

// Declared as returning u32 and taking 1 argument (Sony's declaration in libc.h: int strlen()): the shipped code in
// this file needs it.
// unsigned (ANSI size_t): the shipped code shifts the length logically
extern u32 strlen(void *);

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
        self->mode = 0;
        self->shown = 0;
        self->highlighted = 0;
        self->timer = 0;
    }
}
