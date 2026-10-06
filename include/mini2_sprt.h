// mini2_sprt.h — MINI2.EXE's global packet cursor D_80135D28_primCursor (a Sprt from
// sprt.h), and the 16-byte texture record its sprite builders read from.
//
// Every access goes through the global pointer directly: GCC 2.8.1's alias
// rule lets a char (QImode) store reach any object, so the cursor is reloaded
// after each byte store and kept across the halfword ones (func_8010CCCC,
// func_80101F00). Keep C89 and GCC 2.7.2-clean, like ctx.h.
//
#ifndef MINI2_SPRT_H
#define MINI2_SPRT_H

#include "sprt.h"

typedef struct {
    s16 tpage;                  // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                   // clut id of the TIM (D_80135D58_timClut)
    s16 imageW;                 // TIM image width in VRAM units (D_80135D66_timImageW)
    u16 imageH;                 // TIM image height (D_80135D5A_timImageH)
    u16 uv0;                    // u | v << 8 of the image corner (D_80135D7C_timUv0)
    u8 padA[6];
} Tex;

extern Sprt *D_80135D28_primCursor;
extern void func_8011C3C8(s32, Sprt *);
extern void func_8011C468(Sprt *, s32, s32, s32, s32);

#endif
