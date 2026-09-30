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
    E18 unk5000[2];
    s32 unk5030;
} Obj;

typedef struct {
    u8 pad[0x84];
    u8 unk84;
} Arg;

extern void Banana_DispAddPrim_8010141C(Arg *, void *, s32);

void Banana_DebugTextDraw_8010754C(Obj *o, Arg *a) {
    s32 i;
    Row *r;

    i = 0;
    r = o->rows;
    while (1) {
        if (i >= o->unk5030) {
            break;
        }
        Banana_DispAddPrim_8010141C(a, &r->e[a->unk84], 0);
        i++;
        r++;
    }
    Banana_DispAddPrim_8010141C(a, &o->unk5000[a->unk84], 0);
    o->unk5030 = 0;
}
