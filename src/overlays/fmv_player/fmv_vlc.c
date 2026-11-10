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

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// in FmvPlayer_Decompress's object, right behind its code: a row of 64 codes per leading-zero count (t = count << 8)
// Named by offset: the decoder reads (u8 *)(D_80137AB0_vlcCodeTable - 1) + t with t = count << 8 and a leading-zero
// count of at least 1 (the top bit of the bit buffer is clear on that path), so the row before the table, the end of
// FmvPlayer_Decompress_801379B0's code, is never read: the base is biased by one row, nothing is reached through it.
u32 D_80137AB0_vlcCodeTable[][64] = {
    {
        0x14000002, 0x14000002, 0x14000002, 0x14000002, 0x14000002, 0x14000002, 0x14000002, 0x14000002, 0x140003FE,
        0x140003FE, 0x140003FE, 0x140003FE, 0x140003FE, 0x140003FE, 0x140003FE, 0x140003FE, 0x14000801, 0x14000801,
        0x14000801, 0x14000801, 0x14000801, 0x14000801, 0x14000801, 0x14000801, 0x14000BFF, 0x14000BFF, 0x14000BFF,
        0x14000BFF, 0x14000BFF, 0x14000BFF, 0x14000BFF, 0x14000BFF, 0x10000401, 0x10000401, 0x10000401, 0x10000401,
        0x10000401, 0x10000401, 0x10000401, 0x10000401, 0x10000401, 0x10000401, 0x10000401, 0x10000401, 0x10000401,
        0x10000401, 0x10000401, 0x10000401, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF,
        0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF, 0x100007FF,
        0x100007FF,
    },
    {
        0x24003401, 0x240037FF, 0x24000006, 0x240003FA, 0x24003001, 0x240033FF, 0x24002C01, 0x24002FFF, 0x24000C02,
        0x24000FFE, 0x24000403, 0x240007FD, 0x24000005, 0x240003FB, 0x24002801, 0x24002BFF, 0x18000003, 0x18000003,
        0x18000003, 0x18000003, 0x18000003, 0x18000003, 0x18000003, 0x18000003, 0x180003FD, 0x180003FD, 0x180003FD,
        0x180003FD, 0x180003FD, 0x180003FD, 0x180003FD, 0x180003FD, 0x18001001, 0x18001001, 0x18001001, 0x18001001,
        0x18001001, 0x18001001, 0x18001001, 0x18001001, 0x180013FF, 0x180013FF, 0x180013FF, 0x180013FF, 0x180013FF,
        0x180013FF, 0x180013FF, 0x180013FF, 0x18000C01, 0x18000C01, 0x18000C01, 0x18000C01, 0x18000C01, 0x18000C01,
        0x18000C01, 0x18000C01, 0x18000FFF, 0x18000FFF, 0x18000FFF, 0x18000FFF, 0x18000FFF, 0x18000FFF, 0x18000FFF,
        0x18000FFF,
    },
    {
        0x1C001C01, 0x1C001C01, 0x1C001C01, 0x1C001C01, 0x1C001C01, 0x1C001C01, 0x1C001C01, 0x1C001C01, 0x1C001FFF,
        0x1C001FFF, 0x1C001FFF, 0x1C001FFF, 0x1C001FFF, 0x1C001FFF, 0x1C001FFF, 0x1C001FFF, 0x1C001801, 0x1C001801,
        0x1C001801, 0x1C001801, 0x1C001801, 0x1C001801, 0x1C001801, 0x1C001801, 0x1C001BFF, 0x1C001BFF, 0x1C001BFF,
        0x1C001BFF, 0x1C001BFF, 0x1C001BFF, 0x1C001BFF, 0x1C001BFF, 0x1C000402, 0x1C000402, 0x1C000402, 0x1C000402,
        0x1C000402, 0x1C000402, 0x1C000402, 0x1C000402, 0x1C0007FE, 0x1C0007FE, 0x1C0007FE, 0x1C0007FE, 0x1C0007FE,
        0x1C0007FE, 0x1C0007FE, 0x1C0007FE, 0x1C001401, 0x1C001401, 0x1C001401, 0x1C001401, 0x1C001401, 0x1C001401,
        0x1C001401, 0x1C001401, 0x1C0017FF, 0x1C0017FF, 0x1C0017FF, 0x1C0017FF, 0x1C0017FF, 0x1C0017FF, 0x1C0017FF,
        0x1C0017FF,
    },
    {
        0x20000802, 0x20000802, 0x20000802, 0x20000802, 0x20000802, 0x20000802, 0x20000802, 0x20000802, 0x20000BFE,
        0x20000BFE, 0x20000BFE, 0x20000BFE, 0x20000BFE, 0x20000BFE, 0x20000BFE, 0x20000BFE, 0x20002401, 0x20002401,
        0x20002401, 0x20002401, 0x20002401, 0x20002401, 0x20002401, 0x20002401, 0x200027FF, 0x200027FF, 0x200027FF,
        0x200027FF, 0x200027FF, 0x200027FF, 0x200027FF, 0x200027FF, 0x20000004, 0x20000004, 0x20000004, 0x20000004,
        0x20000004, 0x20000004, 0x20000004, 0x20000004, 0x200003FC, 0x200003FC, 0x200003FC, 0x200003FC, 0x200003FC,
        0x200003FC, 0x200003FC, 0x200003FC, 0x20002001, 0x20002001, 0x20002001, 0x20002001, 0x20002001, 0x20002001,
        0x20002001, 0x20002001, 0x200023FF, 0x200023FF, 0x200023FF, 0x200023FF, 0x200023FF, 0x200023FF, 0x200023FF,
        0x200023FF,
    },
    { 0 },
    {
        0x2C004001, 0x2C004001, 0x2C004001, 0x2C004001, 0x2C0043FF, 0x2C0043FF, 0x2C0043FF, 0x2C0043FF, 0x2C001402,
        0x2C001402, 0x2C001402, 0x2C001402, 0x2C0017FE, 0x2C0017FE, 0x2C0017FE, 0x2C0017FE, 0x2C000007, 0x2C000007,
        0x2C000007, 0x2C000007, 0x2C0003F9, 0x2C0003F9, 0x2C0003F9, 0x2C0003F9, 0x2C000803, 0x2C000803, 0x2C000803,
        0x2C000803, 0x2C000BFD, 0x2C000BFD, 0x2C000BFD, 0x2C000BFD, 0x2C000404, 0x2C000404, 0x2C000404, 0x2C000404,
        0x2C0007FC, 0x2C0007FC, 0x2C0007FC, 0x2C0007FC, 0x2C003C01, 0x2C003C01, 0x2C003C01, 0x2C003C01, 0x2C003FFF,
        0x2C003FFF, 0x2C003FFF, 0x2C003FFF, 0x2C003801, 0x2C003801, 0x2C003801, 0x2C003801, 0x2C003BFF, 0x2C003BFF,
        0x2C003BFF, 0x2C003BFF, 0x2C001002, 0x2C001002, 0x2C001002, 0x2C001002, 0x2C0013FE, 0x2C0013FE, 0x2C0013FE,
        0x2C0013FE,
    },
    {
        0x3400000B, 0x3400000B, 0x340003F5, 0x340003F5, 0x34002002, 0x34002002, 0x340023FE, 0x340023FE, 0x34001003,
        0x34001003, 0x340013FD, 0x340013FD, 0x3400000A, 0x3400000A, 0x340003F6, 0x340003F6, 0x34000804, 0x34000804,
        0x34000BFC, 0x34000BFC, 0x34001C02, 0x34001C02, 0x34001FFE, 0x34001FFE, 0x34005401, 0x34005401, 0x340057FF,
        0x340057FF, 0x34005001, 0x34005001, 0x340053FF, 0x340053FF, 0x34000009, 0x34000009, 0x340003F7, 0x340003F7,
        0x34004C01, 0x34004C01, 0x34004FFF, 0x34004FFF, 0x34004801, 0x34004801, 0x34004BFF, 0x34004BFF, 0x34000405,
        0x34000405, 0x340007FB, 0x340007FB, 0x34000C03, 0x34000C03, 0x34000FFD, 0x34000FFD, 0x34000008, 0x34000008,
        0x340003F8, 0x340003F8, 0x34001802, 0x34001802, 0x34001BFE, 0x34001BFE, 0x34004401, 0x34004401, 0x340047FF,
        0x340047FF,
    },
    {
        0x38002802, 0x38002802, 0x38002BFE, 0x38002BFE, 0x38002402, 0x38002402, 0x380027FE, 0x380027FE, 0x38001403,
        0x38001403, 0x380017FD, 0x380017FD, 0x38000C04, 0x38000C04, 0x38000FFC, 0x38000FFC, 0x38000805, 0x38000805,
        0x38000BFB, 0x38000BFB, 0x38000407, 0x38000407, 0x380007F9, 0x380007F9, 0x38000406, 0x38000406, 0x380007FA,
        0x380007FA, 0x3800000F, 0x3800000F, 0x380003F1, 0x380003F1, 0x3800000E, 0x3800000E, 0x380003F2, 0x380003F2,
        0x3800000D, 0x3800000D, 0x380003F3, 0x380003F3, 0x3800000C, 0x3800000C, 0x380003F4, 0x380003F4, 0x38006801,
        0x38006801, 0x38006BFF, 0x38006BFF, 0x38006401, 0x38006401, 0x380067FF, 0x380067FF, 0x38006001, 0x38006001,
        0x380063FF, 0x380063FF, 0x38005C01, 0x38005C01, 0x38005FFF, 0x38005FFF, 0x38005801, 0x38005801, 0x38005BFF,
        0x38005BFF,
    },
    {
        0x1800001F, 0x1800001F, 0x180003E1, 0x180003E1, 0x1800001E, 0x1800001E, 0x180003E2, 0x180003E2, 0x1800001D,
        0x1800001D, 0x180003E3, 0x180003E3, 0x1800001C, 0x1800001C, 0x180003E4, 0x180003E4, 0x1800001B, 0x1800001B,
        0x180003E5, 0x180003E5, 0x1800001A, 0x1800001A, 0x180003E6, 0x180003E6, 0x18000019, 0x18000019, 0x180003E7,
        0x180003E7, 0x18000018, 0x18000018, 0x180003E8, 0x180003E8, 0x18000017, 0x18000017, 0x180003E9, 0x180003E9,
        0x18000016, 0x18000016, 0x180003EA, 0x180003EA, 0x18000015, 0x18000015, 0x180003EB, 0x180003EB, 0x18000014,
        0x18000014, 0x180003EC, 0x180003EC, 0x18000013, 0x18000013, 0x180003ED, 0x180003ED, 0x18000012, 0x18000012,
        0x180003EE, 0x180003EE, 0x18000011, 0x18000011, 0x180003EF, 0x180003EF, 0x18000010, 0x18000010, 0x180003F0,
        0x180003F0,
    },
    {
        0x1C000028, 0x1C000028, 0x1C0003D8, 0x1C0003D8, 0x1C000027, 0x1C000027, 0x1C0003D9, 0x1C0003D9, 0x1C000026,
        0x1C000026, 0x1C0003DA, 0x1C0003DA, 0x1C000025, 0x1C000025, 0x1C0003DB, 0x1C0003DB, 0x1C000024, 0x1C000024,
        0x1C0003DC, 0x1C0003DC, 0x1C000023, 0x1C000023, 0x1C0003DD, 0x1C0003DD, 0x1C000022, 0x1C000022, 0x1C0003DE,
        0x1C0003DE, 0x1C000021, 0x1C000021, 0x1C0003DF, 0x1C0003DF, 0x1C000020, 0x1C000020, 0x1C0003E0, 0x1C0003E0,
        0x1C00040E, 0x1C00040E, 0x1C0007F2, 0x1C0007F2, 0x1C00040D, 0x1C00040D, 0x1C0007F3, 0x1C0007F3, 0x1C00040C,
        0x1C00040C, 0x1C0007F4, 0x1C0007F4, 0x1C00040B, 0x1C00040B, 0x1C0007F5, 0x1C0007F5, 0x1C00040A, 0x1C00040A,
        0x1C0007F6, 0x1C0007F6, 0x1C000409, 0x1C000409, 0x1C0007F7, 0x1C0007F7, 0x1C000408, 0x1C000408, 0x1C0007F8,
        0x1C0007F8,
    },
    {
        0x20000412, 0x20000412, 0x200007EE, 0x200007EE, 0x20000411, 0x20000411, 0x200007EF, 0x200007EF, 0x20000410,
        0x20000410, 0x200007F0, 0x200007F0, 0x2000040F, 0x2000040F, 0x200007F1, 0x200007F1, 0x20001803, 0x20001803,
        0x20001BFD, 0x20001BFD, 0x20004002, 0x20004002, 0x200043FE, 0x200043FE, 0x20003C02, 0x20003C02, 0x20003FFE,
        0x20003FFE, 0x20003802, 0x20003802, 0x20003BFE, 0x20003BFE, 0x20003402, 0x20003402, 0x200037FE, 0x200037FE,
        0x20003002, 0x20003002, 0x200033FE, 0x200033FE, 0x20002C02, 0x20002C02, 0x20002FFE, 0x20002FFE, 0x20007C01,
        0x20007C01, 0x20007FFF, 0x20007FFF, 0x20007801, 0x20007801, 0x20007BFF, 0x20007BFF, 0x20007401, 0x20007401,
        0x200077FF, 0x200077FF, 0x20007001, 0x20007001, 0x200073FF, 0x200073FF, 0x20006C01, 0x20006C01, 0x20006FFF,
        0x20006FFF,
    },
};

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
