#include "ctx.h"

typedef struct Struct801065F4 {
    char unk0[0x2C54];
    s32 data;                           // caption data: count list, text at +9 (0 = none)
    char unk2C58[0x6];
    s8 highlighted;                     // glyphs recoloured so far
    char unk2C5F[0x5];
    void *vtable;                       // C++ vtable pointer (D_80100198_captionVtable)
} Struct801065F4;

extern s32 D_80100198_captionVtable;

Struct801065F4 *Banana_CaptionCreate_801065F4(Struct801065F4 *self) {
    self->vtable = &D_80100198_captionVtable;
    self->data = 0;
    self->highlighted = 0;
    return self;
}
