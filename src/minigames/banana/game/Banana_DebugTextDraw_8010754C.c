#include "ctx.h"

typedef struct {
    u8 pad[0x28];
} E28;

typedef struct {
    E28 e[2];
} Row;

typedef struct {
    u8 pad[0x18];
} E18;

typedef struct {
    Row rows[256];
    E18 bg[2];                          // background box per buffer
    s32 count;                          // glyph quads used this frame
} Obj;

typedef struct {
    u8 pad[0x84];
    u8 bufIndex;                        // display double-buffer index (Banana_Disp* +0x84)
} Arg;

extern void Banana_DispAddPrim_8010141C(Arg *, void *, s32);

void Banana_DebugTextDraw_8010754C(Obj *o, Arg *a) {
    s32 i;
    Row *r;

    i = 0;
    r = o->rows;

    while (1) {
        if (i >= o->count) {
            break;
        }

        Banana_DispAddPrim_8010141C(a, &r->e[a->bufIndex], 0);
        i++;
        r++;
    }

    Banana_DispAddPrim_8010141C(a, &o->bg[a->bufIndex], 0);
    o->count = 0;
}
