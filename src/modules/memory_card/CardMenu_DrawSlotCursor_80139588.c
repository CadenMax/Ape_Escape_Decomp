#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 unk0[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} UnkE53E0;

typedef struct {
    u16 clut;
    u8 u;
    u8 v;
} TexEnt;

extern Game D_800EC410_game;
extern TexEnt D_8013AFD4_fileScreenTex[];


#define P ((PolyFT4 *)D_800EC410_game.prim)
#define E D_8013AFD4_fileScreenTex[0]

#define OTADD() { \
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot; \
        u32 t = getaddr24(ot); \
        setaddr24m(ot, (u32)D_800EC410_game.prim << 8); \
        setaddr24(D_800EC410_game.prim, t); \
    }

// DrawFileScreen draws it at the chosen slot; DrawSavedSlot also uses it as a fixed frame at (0x38, 0x48).
s32 CardMenu_DrawSlotCursor_80139588(s32 x, s32 y) {
    s32 i;

    P->len = 9;
    P->code = 0x2D;
    P->clut = E.clut;
    P->tpage = 8;
    P->x0 = x;
    P->y0 = y;
    P->x1 = x + 8;
    P->y1 = y;
    P->x2 = x;
    P->y2 = y + 0x30;
    P->x3 = x + 8;
    P->y3 = y + 0x30;
    P->u0 = E.u;
    P->v0 = E.v;
    P->u1 = E.u + 7;
    P->v1 = E.v;
    P->u2 = E.u;
    P->v2 = E.v + 0x2F;
    P->u3 = E.u + 7;
    P->v3 = E.v + 0x2F;
    OTADD();
    D_800EC410_game.prim += sizeof(PolyFT4);

    for (i = 0; i < 16; i++) {
        P->len = 9;
        P->code = 0x2D;
        P->clut = E.clut;
        P->tpage = 8;
        P->x0 = x + 8 + i * 16;
        P->y0 = y;
        P->x1 = x + 8 + i * 16 + 0x10;
        P->y1 = y;
        P->x2 = x + 8 + i * 16;
        P->y2 = y + 0x30;
        P->x3 = x + 8 + i * 16 + 0x10;
        P->y3 = y + 0x30;
        P->u0 = E.u + 8;
        P->v0 = E.v;
        P->u1 = E.u + 0x17;
        P->v1 = E.v;
        P->u2 = E.u + 8;
        P->v2 = E.v + 0x2F;
        P->u3 = E.u + 0x17;
        P->v3 = E.v + 0x2F;
        OTADD();
        D_800EC410_game.prim += sizeof(PolyFT4);
    }

    P->len = 9;
    P->code = 0x2D;
    P->clut = E.clut;
    P->tpage = 8;
    P->x0 = x + 0x108;
    P->y0 = y;
    P->x1 = x + 0x110;
    P->y1 = y;
    P->x2 = x + 0x108;
    P->y2 = y + 0x30;
    P->x3 = x + 0x110;
    P->y3 = y + 0x30;
    P->u0 = E.u + 0x18;
    P->v0 = E.v;
    P->u1 = E.u + 0x1F;
    P->v1 = E.v;
    P->u2 = E.u + 0x18;
    P->v2 = E.v + 0x2F;
    P->u3 = E.u + 0x1F;
    P->v3 = E.v + 0x2F;
    OTADD();
    D_800EC410_game.prim += sizeof(PolyFT4);
    return 0;
}
