// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_Krom2RawAdd
#include "ctx.h"
#include "banana.h"
#include "libapi.h"

// Declared as `u16 *Krom2RawAdd(s32)` (libapi.h declares `s32 Krom2RawAdd(u32)`): the shipped code in this file needs
// it.
extern u16 *Krom2RawAdd(s32);

void Banana_GlyphFromKrom_80106FA4(void *unused, u8 *name, u16 *dst) {
    u16 *src;
    u16 *p;
    s32 i, b, n;

    src = Krom2RawAdd(name[1] | (name[0] << 8));
    if (src != (u16 *)-1) {
        p = dst;

        for (i = 0; ; i++) {
            if (i >= 15) {
                goto tail; // leaving straight to tail keeps the row loop's test at the top (a for/while/break gets rotated); needed for the byte match
            }

            for (b = 7; b >= 0; b--) {
                *p++ = ((*src >> b) & 1) ? 0x7FFF : 0;
            }

            for (b = 15; b >= 8; b--) {
                *p++ = ((*src >> b) & 1) ? 0x7FFF : 0;
            }

            src++;
        }
    } else {
        p = dst;

        for (n = 255; n >= 0; n--) {
            *p++ = 0;
        }
    }
tail:
    for (n = 15; n >= 0; n--) {
        *p++ = 0;
    }
}
