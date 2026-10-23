// caption.c: the caption bar's constructor and destructor, 0x801065F4-0x80106648, Banana_CaptionCreate ..
// Banana_CaptionDestroy in address order. The start of one of the developers' original files, recovered from the link
// layout. MINI3's code is C++ built by a compiler that writes a file's string literals and const data first, then the
// vtables of the classes whose key function the file defines, then the functions, each jump table after its function
// (GCC 2.7.2's cc1plus and PsyQ 4.1's CC1PSX, tested on this machine), so inside one object no vtable follows a jump
// table. This file's vtable D_80100198_captionVtable (its key function is Banana_CaptionDestroy, the class's only
// virtual function; Banana_CaptionCreate stores it) follows jtbl_80100184 of Banana_GamePlay_8010572C, so it starts a
// new object, and game.c ends right before Banana_CaptionCreate (src/minigames/banana/game/game.c). Where the file
// ends is not proven: MINI3's linker leaves no padding between objects, and the 15 functions from
// Banana_CaptionInit_80106648 to Banana_DebugTextDraw_8010754C use no rodata or data of their own that ties them to it
// or puts them elsewhere (the next vtable, D_801001A8 of Banana_DebugTextDestroy_801070B0, follows this one directly,
// which one object allows), so they keep their own files. The file name is ours, from the Banana_Caption prefix; no
// string names it. One setting builds the whole file: GCC 2.7.2 -O2 -G8 with maspsx.
#include "ctx.h"

// The caption bar object.
typedef struct CaptionObj {
    char unk0[0x2C54];
    s32 data;                           // caption data: count list, text at +9 (0 = none)
    char unk2C58[0x6];
    s8 highlighted;                     // glyphs recoloured so far
    char unk2C5F[0x5];
    void *vtable;                       // C++ vtable pointer (D_80100198_captionVtable)
} CaptionObj;

extern u8 D_80100198_captionVtable[];
extern void __builtin_delete(void);

CaptionObj *Banana_CaptionCreate_801065F4(CaptionObj *self) {
    self->vtable = D_80100198_captionVtable;
    self->data = 0;
    self->highlighted = 0;
    return self;
}

void Banana_CaptionDestroy_80106610(CaptionObj *obj, s32 flags) {
    obj->vtable = D_80100198_captionVtable;
    obj->data = 0;

    if (flags & 1) {
        __builtin_delete();
    }
}
