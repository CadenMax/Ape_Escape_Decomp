// fmv.h: the FMV player overlay (bns.0CF000, src/overlays/fmv_player): the functions its files share.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef FMV_H
#define FMV_H

// src/overlays/fmv_player/FmvPlayer_Decompress_801379B0.s (handwritten assembly)
extern u8 *FmvPlayer_Decompress_801379B0(u8 *dst, u8 *src, s32 n);

// src/overlays/fmv_player/fmv_vlc.c
extern void FmvPlayer_DecodeVlc_80137720(u16 *bs, u16 *out);

#endif // FMV_H
