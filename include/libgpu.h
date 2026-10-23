// libgpu.h: Sony's Psy-Q libgpu primitive types and P_TAG macros, under the SDK's own names.
// The names, field names and layouts are copied from Psy-Q's LIBGPU.H (~/ape-tools/psyq/v45/INCLUDE,
// the SDK release whose objects the game links; v40-v47 agree on every type here), so they are SDK
// evidence (docs/glossary.md). Only the member types are spelled with ctx.h's names: Sony's u_long /
// u_char / u_short are u32 / u8 / u16 here and short is s16 (same sizes and signedness), so the header
// needs nothing beyond ctx.h and a pointer to a member never mixes `unsigned long` with u32.
//
// A file that builds a primitive through a different view (x/y pairs, uv or colours as whole words, a
// tpage word in front of the primitive, u16 coordinates) keeps that view locally: the bytes depend on the
// field split. A local `u8 tag[3], len` tag was replaced by setlen() where the build stays byte-identical
// (the len byte is the same sb either way). The ordering-table entry itself is u32 ot[] in the game
// block (game.h) and in Sony's API; the 24-bit OT link through lwl/swl is the game's own tag24.h.
// include/game.h keeps its PsxRect / PsxDrawEnv / PsxDispEnv (RECT / DRAWENV / DISPENV layouts) because
// the BNS modules that include game.h still define their own 4-byte P_TAG.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBGPU_H
#define LIBGPU_H

// The first word of every primitive: the next primitive's address (low 24 bits) and the length in words.
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

// A frame-buffer rectangle (LoadImage, StoreImage, ClearImage, SetDrawArea, SetDrawMove ...).
typedef struct {
    s16 x, y;                           // offset point on VRAM
    s16 w, h;                           // width and height
} RECT;

// Flat triangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} POLY_F3;

// Flat quadrangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} POLY_F4;

// Flat textured triangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    s16 x2, y2;
    u8 u2, v2; u16 pad1;
} POLY_FT3;

// Flat textured quadrangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    s16 x2, y2;
    u8 u2, v2; u16 pad1;
    s16 x3, y3;
    u8 u3, v3; u16 pad2;
} POLY_FT4;

// Gouraud quadrangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

// Unconnected flat line.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

// Free-size sprite.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 w, h;
} SPRT;

// 16x16 sprite.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
} SPRT_16;

// 8x8 sprite.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
} SPRT_8;

// Free-size tile.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

// Drawing tpage (SetDrawTPage).
typedef struct {
    u32 tag;
    u32 code[1];
} DR_TPAGE;

// Primitive handling macros.
#define setlen(p, _len) (((P_TAG *) (p))->len = (u8) (_len))
#define setaddr(p, _addr) (((P_TAG *) (p))->addr = (u32) (_addr))
#define setcode(p, _code) (((P_TAG *) (p))->code = (u8) (_code))

#define getlen(p) (u8) (((P_TAG *) (p))->len)
#define getcode(p) (u8) (((P_TAG *) (p))->code)
#define getaddr(p) (u32) (((P_TAG *) (p))->addr)

#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define termPrim(p) setaddr(p, 0xffffffff)

#define getTPage(tp, abr, x, y) \
    ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))

#endif // LIBGPU_H
