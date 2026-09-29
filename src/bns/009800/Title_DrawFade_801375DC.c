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
    Tag *unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0, w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Mode;

extern GfxCtx D_800EC410;
extern s16 D_8013783A_fadeLevel;
extern s16 D_80137838_fadeState;

/* Full-screen tile with intensity fadeLevel * 255 / 30, blended additively
 * (white) in fade states 0 and 3 and subtractively (black) otherwise. */
s32 Title_DrawFade_801375DC(void) {
    u8 *prim = D_800EC410.prim;
    s32 c = D_8013783A_fadeLevel * 255 / 30;

    ((Tile *)prim)->len = 3;
    ((Tile *)prim)->code = 0x62;
    ((Tile *)prim)->w = 0x180;
    ((Tile *)prim)->x0 = 0;
    ((Tile *)prim)->y0 = 0;
    ((Tile *)prim)->h = 0x100;
    ((Tile *)prim)->r0 = ((Tile *)prim)->g0 = ((Tile *)prim)->b0 = c;
    {
        Tag *ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }
    prim += 0x10;
    if (D_80137838_fadeState == 0 || D_80137838_fadeState == 3) {
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000220;
    } else {
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000240;
    }
    {
        Tag *ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }
    prim += 8;
    D_800EC410.prim = prim;
    return 0;
}
