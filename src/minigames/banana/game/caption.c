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
// or puts them elsewhere (the next vtable, D_801001A8_debugTextVtable of Banana_DebugTextDestroy_801070B0, follows this one directly,
// which one object allows), so they keep their own files. The file name is ours, from the Banana_Caption prefix; no
// string names it. One setting builds the whole file: GCC 2.7.2 -O2 -G8 with maspsx.
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES___builtin_delete
#include "ctx.h"
#include "banana.h"

// Declared as taking no arguments (banana.h declares `void __builtin_delete(void *)`): the shipped code in this file
// needs it.
extern void __builtin_delete(void);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// The class's vtable, beside its key function (the destructor, the class's only virtual function).
BananaVtableSlot D_80100198_captionVtable[] = {
    { 0 }, { 0, 0, (void (*)(void *, s32))Banana_CaptionDestroy_80106610 },
};

BananaCaption *Banana_CaptionCreate_801065F4(BananaCaption *self) {
    self->vtable = D_80100198_captionVtable;
    self->data = 0;
    self->highlighted = 0;
    return self;
}

void Banana_CaptionDestroy_80106610(BananaCaption *obj, s32 flags) {
    obj->vtable = D_80100198_captionVtable;
    obj->data = 0;

    if (flags & 1) {
        __builtin_delete();
    }
}
