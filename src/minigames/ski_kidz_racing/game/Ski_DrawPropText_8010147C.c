// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80137F24_propGlyphs
#define DECLARES_D_80138024_propGlyphsExt
#include "ctx.h"
#include "sprt.h"
#include "ski.h"

// Declared as `u16 D_80137F24_propGlyphs[]` (ski.h declares `u8 D_80137F24_propGlyphs[]`): the shipped code in this
// file needs it.
extern u16 D_80137F24_propGlyphs[];

// Declared as `volatile u8 D_80138024_propGlyphsExt[]` (ski.h declares `u8 D_80138024_propGlyphsExt[]`): the shipped
// code in this file needs it.
// volatile: keeps the (s8) reads as lbu + sll/sra instead of lb; needed for the byte match
extern volatile u8 D_80138024_propGlyphsExt[];

void Ski_DrawPropText_8010147C(s16 x, s16 y, u8 *str, s16 clut) {
    u8 *s;
    u8 c;
    s16 w;
    s32 dx;
    u16 uv;
    s32 dy;
    s16 k;
    s32 wh;
    s32 ww;
    s16 sp;
    void *ot;
    SPRT *p;
    s16 n;
    s32 sh;

    if (x < 0) {
        s32 a, e;

        s = str;
        w = 0;
        // goto done: leaving the loop by goto keeps the c == 0 test where it is (a break gets the test
        // rotated); needed for the byte match
        for (;;) {
            c = *s++;
            if (c == 0) {
                goto done;
            }

            if (c >= 0x21) {
                c -= 0x20;
                if (c < 0x40) {
                    wh = D_80137F24_propGlyphs[c * 2 + 1];
                    a = 0;
                    e = 2;
                } else {
                    k = (u8)(c - 0x40) * 8;
                    a = (s8)D_80138024_propGlyphsExt[k];
                    wh = (D_80138024_propGlyphsExt[k + 5] << 8) | D_80138024_propGlyphsExt[k + 4];
                    e = 2;
                }

                w += e + (a + (wh & 0xFF));
            } else if (c == 0x20) {
                w += 12;
            }
        }
done:
        x = (x & 0x7FFF) - (w >> 1);
    }

    sh = 8;
    clut += 0x78E4;
    ot = D_801403A4_curOt + 0x43E;

    for (;;) {
        c = *str++;
        if (c == 0) {
            return;
        }

        if (c < 0x20) {
            if (c >= 0x10) {
                clut = c + 0x78D4;
            }

            continue;
        }

        if (c >= 0x21) {
        c -= 0x20;

        if (D_8014040E_propTextCount >= 0x40) {
            return;
        }

        if (c < 0x40) {
            uv = D_80137F24_propGlyphs[c * 2] + 0x4000;
            wh = D_80137F24_propGlyphs[c * 2 + 1];

            if (uv & 1) {
                dx = -1;
                uv = D_80137F24_propGlyphs[c * 2] + 0x3FFF;
                wh++;
            } else {
                dx = 0;
            }

            dy = 0;
            sp = 2;
        } else {
            c -= 0x40;
            k = c * 8;
            dx = (s8)D_80138024_propGlyphsExt[k];
            dy = (s8)D_80138024_propGlyphsExt[k + 1];
            uv = ((D_80138024_propGlyphsExt[k + 3] << sh) + D_80138024_propGlyphsExt[k + 2]) - 0x8000;
            wh = (D_80138024_propGlyphsExt[k + 5] << 8) | D_80138024_propGlyphsExt[k + 4];
            sp = 2;
        }

        ww = wh & 0xFF;
        n = D_8014040E_propTextCount++;
        p = &D_801420C8_propTextSprites[D_801403D0_bufIdx][n];
        p->x0 = x + dx;
        p->y0 = y + dy;
        *(u16 *)&p->u0 = uv;
        p->w = ww;
        p->clut = clut;
        p->h = (u32)(wh << 16) >> 24;
        AddPrim(ot, p);
        ot = p;
        x += sp + (dx + ww);
        } else {
            x += 12;
        }
    }
}
