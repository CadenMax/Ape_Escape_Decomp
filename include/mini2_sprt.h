/*
 * mini2_sprt.h — the GPU sprite packet MINI2.EXE builds through the global
 * packet cursor D_800BCE24, and the 16-byte texture record it reads from.
 *
 * Every access goes through the global pointer directly: GCC 2.8.1's alias
 * rule lets a char (QImode) store reach any object, so the cursor is reloaded
 * after each byte store and kept across the halfword ones (func_8010CCCC,
 * func_80101F00). Keep C89 and GCC 2.7.2-clean, like ctx.h.
 */
#ifndef MINI2_SPRT_H
#define MINI2_SPRT_H

typedef struct {
    u8 tag0;
    u8 tag1;
    u8 tag2;
    u8 len;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
} Sprt;

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u8 padA[6];
} Tex;

extern Sprt *D_800BCE24;
extern void func_8011C3C8(s32, Sprt *);
extern void func_8011C468(Sprt *, s32, s32, s32, s32);

#endif
