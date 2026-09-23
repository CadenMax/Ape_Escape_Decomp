#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    u32 xy;
    u16 uv, clut;
    u32 wh;
} Packet;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Packet *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

void func_8005F6BC(s32 x, s32 y, u32 v, s16 *arr) {
    s32 n = 0;
    Packet *p = D_800EC410.prim;
    u32 *ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);

    if (arr[0] >= v)
        n = 0x1F5;
    if (arr[1] >= v)
        n--;
    if (arr[2] >= v)
        n--;
    if (n != 0) {
        p->clut = (n << 6) | 0x37;
        p->mode = 0xE100023D;
        p->len = 5;
        p->code = 0x65;
        p->xy = (y << 16) | x;
        p->wh = 0x200010;
        p->uv = 0xE090;
        addp(ot, p);
        p++;
        D_800EC410.prim = p;
    }
}
