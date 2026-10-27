// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_AddPrim
#include "ctx.h"
#include "ski.h"

typedef struct Prim {
    u8 pad0;
    u8 pad1;
    u8 pad2;
    u8 len;
    u32 code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} Prim;

// Declared as taking ot as s32 and p as Prim * (Sony's declaration in libgpu.h: void AddPrim(void *ot, void *p)): the
// shipped code in this file needs it.
extern void AddPrim(s32, Prim *);

// step: 0..0x3F (Ski_RaceLoop's local exit timer while it is below 0x40); sets both the rotation and the size of the squares
void Ski_DrawWipe_80121A58(s32 ot, Prim *p, s16 step) {
    s16 x;
    s16 y;
    s16 sc;
    s16 *tbl;
    s16 *ptr;
    s32 mul;
    s32 sn;
    s32 cs;

    sc = 0x40 - step;
    tbl = D_8013906C_sinTable;
    ptr = tbl + (((step * 4) - 0x80) & 0x3FF);
    mul = sc * 0x4F30;
    sn = (*ptr * mul) >> 25;
    cs = (tbl[((step * 4) - 0x180) & 0x3FF] * mul) >> 25;

    y = 0x10;
    do {
        x = 0x14;
        do {
            p->len = 5;
            p->code = 0x28000000;
            p->x0 = x - sn;
            p->y0 = y - cs;
            p->x1 = x + cs;
            p->y1 = y - sn;
            p->x2 = x - cs;
            p->y2 = y + sn;
            p->x3 = x + sn;
            p->y3 = y + cs;
            AddPrim(ot, p);
            p++;
            x += 0x38;
        } while (x < 0x15C);

        y += 0x38;
    } while (y < 0x11C);
}
