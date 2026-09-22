#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    s16 x, y, w, h;
} Rect;

extern GfxCtx D_800EC410;
extern u8 *D_800EC414;
extern s32 D_80138D3C;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);

void func_801373A0(void) {
    s32 n = D_80138D3C;
    s32 k = 0;
    u8 *prim;
    DrawBuf *buf;
    Tag *ot;
    Rect r;

    if (n >= 6 && n < 100) {
        switch (n % 15) {
        case 0:
            k = 1;
            break;
        case 7:
            k = 2;
            break;
        }
    }
    if (k != 0) {
        prim = D_800EC410.prim;
        r.w = 0x10;
        r.h = 0x10;
        r.x = 0x230;
        buf = &D_800EC410.buf[D_800EC410.bufIdx];
        ot = &buf->ot[0xFFF];
        switch (k) {
        case 1:
            r.y = 0x70;
            break;
        case 2:
            r.y = 0xB0;
            break;
        }
        func_8002B3A0(prim, &r, 0x230, 0x30);
        addPrim24(ot, prim);
        prim += 0x18;
        D_800EC414 = prim;
    }
}
