// mini2_sprt.h — MINI2.EXE's global packet cursor D_80135D28_primCursor (a Sprt from
// sprt.h); the 16-byte texture record its sprite builders read from (Tex) is in boxing.h.
//
// Every access goes through the global pointer directly: GCC 2.8.1's alias
// rule lets a char (QImode) store reach any object, so the cursor is reloaded
// after each byte store and kept across the halfword ones (func_8010CCCC,
// func_80101F00). Keep C89 and GCC 2.7.2-clean, like ctx.h.
//
#ifndef MINI2_SPRT_H
#define MINI2_SPRT_H

#include "sprt.h"
#include "boxing.h"

extern Sprt *D_80135D28_primCursor;
extern void func_8011C3C8(s32, Sprt *);
extern void func_8011C468(Sprt *, s32, s32, s32, s32);

#endif
