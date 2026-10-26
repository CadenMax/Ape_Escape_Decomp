// gpuwords.h: GPU primitives as the effect and debris code writes them, a word at a time (layout facts: the order is
// Sony's, include/libgpu.h, but each colour goes in with its code byte and each x, y or u, v pair as one word, which
// the stores in the bytes need).
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef GPUWORDS_H
#define GPUWORDS_H

#include "ottag.h"
#include "libgpu.h"

// Sony's POLY_G3 (libgpu.h): each colour with its code byte, and each vertex's x and y.
typedef struct PolyG3Words {
    OtTag tag;              // 0x00
    u32 c0;                 // 0x04 colour 0 and the GPU code (0x32: POLY_G3, semi-transparent)
    u32 xy0;                // 0x08 vertex 0, x | y << 16 (a GTE screen xy)
    u32 c1;                 // 0x0C colour 1
    u32 xy1;                // 0x10 vertex 1
    u32 c2;                 // 0x14 colour 2
    u32 xy2;                // 0x18 vertex 2
} PolyG3Words;

// Sony's POLY_FT4 (libgpu.h): colour + code, then each vertex's x, y and u, v (with the clut / tpage halfword beside
// uv0 / uv1 kept in the uv word) as words.
typedef struct PolyFT4Words {
    OtTag tag;              // 0x00
    u32 c0;                 // 0x04 colour and the GPU code
    u32 xy0;                // 0x08 vertex 0
    u32 uv0;                // 0x0C u0, v0 and the clut
    u32 xy1;                // 0x10 vertex 1
    u32 uv1;                // 0x14 u1, v1 and the tpage
    u32 xy2;                // 0x18 vertex 2
    u16 uv2;                // 0x1C u2, v2
    u16 pad2;               // 0x1E the GPU packet's unused uv halfword (POLY_FT4 pad); sent to the GPU with the packet
    u32 xy3;                // 0x20 vertex 3
    u16 uv3;                // 0x24 u3, v3
    u16 pad3;               // 0x26 the GPU packet's unused uv halfword (POLY_FT4 pad); sent to the GPU with the packet
} PolyFT4Words;

// Sony's SPRT (libgpu.h) with u0 / v0 as one halfword and w / h as one word, the way MINI1's HUD stores them.
typedef struct SprtWords {
    u32 tag;                // 0x00
    u32 c0;                 // 0x04 colour and the GPU code
    s16 x0;                 // 0x08
    s16 y0;                 // 0x0A
    u16 uv;                 // 0x0C u0 | v0 << 8
    u16 clut;               // 0x0E
    s32 wh;                 // 0x10 w | h << 16
} SprtWords;

#endif // GPUWORDS_H
