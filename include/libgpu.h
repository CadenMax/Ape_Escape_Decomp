// libgpu.h: Sony's Psy-Q libgpu types (primitives, RECT, the drawing and display environments) and primitive
// macros, under the SDK's own names.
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
// block (game.h) and in Sony's API; read as bitfields it is ottag.h's OtTag (4 bytes, so an OT is an array of
// them, which this header's 8-byte P_TAG cannot be), and the 24-bit OT link through lwl/swl is the game's own
// tag24.h. The game block's draw buffers (include/game.h DrawBuffer) hold this header's DRAWENV and DISPENV.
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

// Packed drawing environment.
typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;

// Drawing environment (PutDrawEnv, SetDefDrawEnv).
typedef struct {
    RECT clip;                          // clip area
    s16 ofs[2];                         // drawing offset
    RECT tw;                            // texture window
    u16 tpage;                          // texture page
    u8 dtd;                             // dither flag (0: off, 1: on)
    u8 dfe;                             // flag to draw on display area (0: off, 1: on)
    u8 isbg;                            // enable to auto-clear
    u8 r0, g0, b0;                      // initial background color
    DR_ENV dr_env;                      // reserved
} DRAWENV;

// Display environment (PutDispEnv, SetDefDispEnv).
typedef struct {
    RECT disp;                          // display area
    RECT screen;                        // display start point
    u8 isinter;                         // interlace 0: off 1: on
    u8 isrgb24;                         // RGB24 bit mode
    u8 pad0, pad1;                      // reserved
} DISPENV;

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

// Gouraud triangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3;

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

// Gouraud textured triangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2; u16 pad2;
} POLY_GT3;

// Gouraud textured quadrangle.
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2; u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3; u16 pad3;
} POLY_GT4;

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

// Drawing mode (SetDrawMode).
typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

// Drawing area (SetDrawArea).
typedef struct {
    u32 tag;
    u32 code[2];
} DR_AREA;

// Texture window (SetTexWindow).
typedef struct {
    u32 tag;
    u32 code[2];
} DR_TWIN;

// Drawing offset (SetDrawOffset).
typedef struct {
    u32 tag;
    u32 code[2];
} DR_OFFSET;

// Move image (SetDrawMove).
typedef struct {
    u32 tag;
    u32 code[5];
} DR_MOVE;

// Drawing tpage (SetDrawTPage).
typedef struct {
    u32 tag;
    u32 code[1];
} DR_TPAGE;

// Mask-bit setting (SetDrawStp).
typedef struct {
    u32 tag;
    u32 code[2];
} DR_STP;

// A multi-purpose TIM image (ReadTIM's result).
typedef struct {
    u32 mode;                           // pixel mode
    RECT *crect;                        // CLUT rectangle on frame buffer
    u32 *caddr;                         // CLUT address on main memory
    RECT *prect;                        // texture image rectangle on frame buffer
    u32 *paddr;                         // texture image address on main memory
} TIM_IMAGE;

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
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3f))

// The draw-mode (texture page) command word: GPU command 0xE1 with the dither (dtd) and draw-to-display (dfe) bits
// and a getTPage() value (Sony header).
#define _get_mode(dfe, dtd, tpage) ((0xe1000000) | ((dtd) ? 0x0200 : 0) | ((dfe) ? 0x0400 : 0) | ((tpage) & 0x9ff))
#define setDrawTPage(p, dfe, dtd, tpage) setlen(p, 1), ((u32 *) (p))[1] = _get_mode(dfe, dtd, tpage)
// The mask-bit command (GPU command 0xE6): pbw 1 sets the mask bit on every pixel drawn (Sony header).
#define setDrawStp(p, pbw) setlen(p, 2), ((u32 *) p)[1] = 0xe6000000 | (pbw ? 0x01 : 0), ((u32 *) p)[2] = 0

// Primitive member macros.
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), (p)->x3 = (_x3), (p)->y3 = (_y3)
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)
#define setUVWH(p, _u0, _v0, _w, _h) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0), \
    (p)->u2 = (_u0), (p)->v2 = (_v0) + (_h), (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h)

// Primitive initializers (length and GPU code).
#define setPolyF4(p) setlen(p, 5), setcode(p, 0x28)
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2c)

// GPU primitive codes: the values Sony's LIBGPU.H initializers pass to setcode (setPolyF3 0x20, setPolyFT3 0x24,
// setPolyF4 0x28, setPolyFT4 0x2c, setPolyG3 0x30, setPolyGT3 0x34, setPolyG4 0x38, setPolyGT4 0x3c, setLineF2 0x40,
// setLineF3 0x48, setLineF4 0x4c, setLineG2 0x50, setLineG3 0x58, setLineG4 0x5c, setTile 0x60, setSprt 0x64,
// setTile1 0x68, setTile8 0x70, setSprt8 0x74, setTile16 0x78, setSprt16 0x7c), and the two bits Sony's
// setSemiTrans(p, 1) and setShadeTex(p, 1) set. Sony has no names for these numbers; the names follow the primitive
// types. A code written into a primitive's code byte is the OR of one primitive and its bits.
#define GPU_CODE_POLY_F3 0x20
#define GPU_CODE_POLY_FT3 0x24
#define GPU_CODE_POLY_F4 0x28
#define GPU_CODE_POLY_FT4 0x2C
#define GPU_CODE_POLY_G3 0x30
#define GPU_CODE_POLY_GT3 0x34
#define GPU_CODE_POLY_G4 0x38
#define GPU_CODE_POLY_GT4 0x3C
#define GPU_CODE_LINE_F2 0x40
#define GPU_CODE_LINE_F3 0x48
#define GPU_CODE_LINE_F4 0x4C
#define GPU_CODE_LINE_G2 0x50
#define GPU_CODE_LINE_G3 0x58
#define GPU_CODE_LINE_G4 0x5C
#define GPU_CODE_TILE 0x60
#define GPU_CODE_SPRT 0x64
#define GPU_CODE_TILE_1 0x68
#define GPU_CODE_TILE_8 0x70
#define GPU_CODE_SPRT_8 0x74
#define GPU_CODE_TILE_16 0x78
#define GPU_CODE_SPRT_16 0x7C
#define GPU_CODE_SEMI_TRANS 0x02        // setSemiTrans(p, 1): semi-transparent
#define GPU_CODE_SHADE_TEX 0x01         // setShadeTex(p, 1): texture drawn without shading (raw texture)

// Functions, with the prototypes of Psy-Q's LIBGPU.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBGPU.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (docs/tools.md, check-c).
#ifndef DECLARES_PutDispEnv
DISPENV *PutDispEnv(DISPENV *env);
#endif
#ifndef DECLARES_SetDefDispEnv
DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
#endif
#ifndef DECLARES_PutDrawEnv
DRAWENV *PutDrawEnv(DRAWENV *env);
#endif
#ifndef DECLARES_SetDefDrawEnv
DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
#endif
TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg);
int ClearImage(RECT *rect, u8 r, u8 g, u8 b);
int ClearImage2(RECT *rect, u8 r, u8 g, u8 b);
int DrawSync(int mode);
#ifndef DECLARES_LoadImage
int LoadImage(RECT *rect, u32 *p);
#endif
int MoveImage(RECT *rect, int x, int y);
int OpenTIM(u32 *addr);
int ResetGraph(int mode);
int SetGraphDebug(int level);
#ifndef DECLARES_StoreImage
int StoreImage(RECT *rect, u32 *p);
#endif
#ifndef DECLARES_ClearOTag
u32 *ClearOTag(u32 *ot, int n);
#endif
u32 *ClearOTagR(u32 *ot, int n);
u32 DrawSyncCallback(void (*func)(void));
u16 GetClut(int x, int y);
u16 GetTPage(int tp, int abr, int x, int y);
#ifndef DECLARES_AddPrim
void AddPrim(void *ot, void *p);
#endif
#ifndef DECLARES_AddPrims
void AddPrims(void *ot, void *p0, void *p1);
#endif
#ifndef DECLARES_DrawOTag
void DrawOTag(u32 *p);
#endif
void DrawPrim(void *p);
void SetDispMask(int mask);
#ifndef DECLARES_SetDrawArea
void SetDrawArea(DR_AREA *p, RECT *r);
#endif
#ifndef DECLARES_SetDrawEnv
void SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);
#endif
#ifndef DECLARES_SetDrawMode
void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
#endif
#ifndef DECLARES_SetDrawTPage
void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage);
#endif
#ifndef DECLARES_SetDrawMove
void SetDrawMove(DR_MOVE *p, RECT *rect, int x, int y);
#endif
#ifndef DECLARES_SetDrawOffset
void SetDrawOffset(DR_OFFSET *p, u16 *ofs);
#endif
#ifndef DECLARES_SetDrawStp
void SetDrawStp(DR_STP *p, int pbw);
#endif
void SetPolyFT4(POLY_FT4 *p);
#ifndef DECLARES_SetPolyGT4
void SetPolyGT4(POLY_GT4 *p);
#endif
void SetSemiTrans(void *p, int abe);
void SetShadeTex(void *p, int tge);
#ifndef DECLARES_SetSprt
void SetSprt(SPRT *p);
#endif
void SetSprt8(SPRT_8 *p);
void SetTexWindow(DR_TWIN *p, RECT *tw);
void SetTile(TILE *p);
#ifndef DECLARES_LoadImage2
int LoadImage2(RECT *rect, u32 *p);
#endif

#endif // LIBGPU_H
