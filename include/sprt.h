// sprt.h — GPU packet layouts the minigame overlays build by hand (byte
// fields, no P_TAG bitfields): the 20-byte sprite and the 12-byte
// two-word mode packet. The minigames' sprite code uses libgpu.h's SPRT (setlen() for the length
// byte), which builds the same bytes; Sprt has no users left. Keep C89 and GCC 2.7.2-clean, like ctx.h.
//
#ifndef SPRT_H
#define SPRT_H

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
    u32 tag;
    u32 code0;
    u32 code1;
} DrMode;

#endif
