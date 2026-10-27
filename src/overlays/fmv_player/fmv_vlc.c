// fmv_vlc.c: the FMV player's VLC decoder, 0x80137720-0x801379A8, FmvPlayer_DecodeVlc_80137720 (1 function). One
// of the developers' original files, recovered from the link layout: it starts at 0x80137720, 16-aligned right
// behind the data of LIBPRESS BUILD (DecDCTvlcBuild's table, 0x80136910-0x80137720), and its code is padded to
// 0x801379B0, where the next object, the handwritten FmvPlayer_Decompress_801379B0, starts; it has no data of its
// own (build/tu-map/bns.tsv). The disassembly carried it as data words until 2026-10-24 (docs/hidden-code.md). The
// file name is ours. It builds with GCC 2.7.2 -O2 -G8 -mhard-float and gas, pinned (tools/compiler_assignments.json):
// 2.7.2 is the only compiler here whose alloca rounds by 14 and probes the new stack word, as the original does.
#include "ctx.h"
#include "inline_n.h"
#include "gte_extra.h"
#include "fmv.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
// in FmvPlayer_Decompress's object, right behind its code: a row of 64 codes per leading-zero count (t = count << 8)
extern u32 D_80137AB0_vlcCodeTable[][64];

// strNextVlc's VLC step for the IKI frames (it stands where the sample calls DecDCTvlc2): turns one frame's
// bitstream `bs` into MDEC codes at `out`. The header's first two halfwords are copied; the 16x16 block count from
// its width and height (bs[2], bs[3]) gives n = 6 codes per block; each block's first code comes from the two byte
// planes FmvPlayer_Decompress_801379B0 unpacks (bs[4] bytes of packed data at bs + 5); the rest are read from the
// 16-bit bit stream behind them with the GTE's leading-zero counter (LZCS/LZCR): a leading 1 is end of block (0xFE00,
// 2 bits) or a short code (3 bits: 1 or 0x3FF); 1-8 leading zeros index D_80137AB0_vlcCodeTable by the zero count and
// the bits after them (code in the low 16 bits, its length in the top 6); exactly 5 zeros is an escape, a raw 16-bit
// code after the 6-bit prefix; 9 or more skip 9 bits and then index the table the same way. The output is padded
// with 0xFE00 up to out[0] * 2 + 2 halfwords.
void FmvPlayer_DecodeVlc_80137720(u16 *bs, u16 *out) {
    s32 n;
    u16 *p;
    u8 *hi;
    u8 *lo;
    u32 bits;
    s32 left;
    u16 *dst;
    s32 len;
    s32 t;
    u32 v;
    u16 *end;
    u8 *src;
    u8 *buf;
    s32 mb;
    s32 c;

    out[0] = bs[0];
    out[1] = bs[1];
    mb = ((bs[2] + 15) >> 4) * ((bs[3] + 15) >> 4);
    // 3 * mb, then n = 6 * mb codes and len = 12 * mb bytes of byte planes, written as shifts: the byte match needs
    // the product built in len's own register
    len = mb << 1;
    len += mb;
    n = len << 1;
    len <<= 2;
    p = bs + 5;
    src = (u8 *)p;
    p = (u16 *)((u8 *)p + bs[4]);
    buf = FmvPlayer_Decompress_801379B0(__builtin_alloca(len), src, len);
    bits = p[0];
    bits <<= 16;
    bits |= p[1];
    p += 2;
    left = 16;
    hi = buf;
    lo = hi + n;
    dst = out + 2;

    while (--n != -1) {
        *dst++ = (*hi++ << 8) | *lo++;

        while (1) {
            gte_ldlzc(bits);

            if ((s32)bits < 0) {
                c = bits >> 29;
                if (c < 6) {
                    *dst++ = 0xFE00;
                    left -= 2;
                    bits <<= 2;

                    if (left <= 0) {
                        left += 16;
                        bits |= *p++ << (16 - left);
                    }
                    break;
                }

                len = 3;
                c = (c == 6) ? 1 : 0x3FF;
                *dst++ = c;
            } else {
                gte_ReadLzcr(len);
                t = len << 8;

                if ((bits >> 23) == 0) {
                    left -= 9;
                    bits <<= 9;

                    if (left <= 0) {
                        left += 16;
                        bits |= *p++ << (16 - left);
                    }

                    len -= 9;
                } else if (len == 5) {
                    left -= 6;
                    bits <<= 6;

                    if (left <= 0) {
                        left += 16;
                        bits |= *p++ << (16 - left);
                    }

                    *dst++ = bits >> 16;
                    len = 16;
                    // goto consume jumps into the shared bit-consume step; a copy of it here changes the code; needed for the byte match
                    goto consume;
                }

                t += (bits >> (23 - len)) & 0xFC;
                v = *(u32 *)((u8 *)(D_80137AB0_vlcCodeTable - 1) + t); // row 0 is one leading zero
                len = v >> 26;
                dst++;
                dst[-1] = v;            // the store after the increment, as the original schedules it
            }

        consume:
            left -= len;
            bits <<= len;

            if (left <= 0) {
                left += 16;
                bits |= *p++ << (16 - left);
            }
        }
    }

    end = (u16 *)((u8 *)out + (out[0] * 4 + 4));
    while (dst < end) {
        *dst++ = 0xFE00;
    }
}
