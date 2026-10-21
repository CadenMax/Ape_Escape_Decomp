#include "ctx.h"
#include "game.h"

typedef char *va_list;
#define va_start(ap, last) (ap = (char *)&(last) + 4)
#define va_arg(ap, T) (((T *)(ap += 4))[-1])
#define va_end(ap)

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u32 code;
} Mode;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 offsetX;                        // pixels printed on the current line
    s32 line;                           // line number; glyph y = y + line*8
} DebugTextState;

extern Game D_800EC410_game;
extern DebugTextState D_800DF898_debugText;
extern s32 D_800DF8BC_debugTextColour;
extern s32 D_800DF8C0_debugTextTpage;

extern void DebugText_PutChar_8008C514(s32);

void DebugText_Printf_8008C7D0(s8 *fmt, ...) {
    s8 buf[32];
    va_list ap;
    Tag *ot;
    Mode *p;
    s32 i;
    s32 c;
    s32 n;
    s32 v;
    s32 neg;
    s32 width;
    u32 u;
    u32 d;
    s8 *s;

    width = 0;
    ot = (Tag *)&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;

    if ((s16)D_800EC410_game.debugText == 0) {
        return;
    }

    va_start(ap, fmt);
    D_800DF8C0_debugTextTpage = 0x1F;
    D_800DF8BC_debugTextColour = 0;
    i = 1;
    for (c = fmt[0]; c != 0; c = fmt[i++]) {
        switch (c) {
        case '\n':
            D_800DF898_debugText.offsetX = 0;
            D_800DF898_debugText.line++;
            break;
        case '`':
            D_800DF8BC_debugTextColour = fmt[i++] - '0';
            break;
        case '%':
            c = fmt[i++];
            if ((u32)(c - '1') < 9) {
                width = c - '0';
                c = fmt[i++];
            }

            switch (c) {
            case 'd':
                n = 0;
                v = va_arg(ap, s32);
                neg = 0;

                if (v < 0) {
                    neg = 1;
                    v = -v;
                }

                do {
                    buf[n++] = v % 10 + 0x10;
                    v /= 10;
                } while (v != 0);

                if (neg) {
                    buf[n++] = 0xD;
                }

                if (width) {
                    D_800DF898_debugText.offsetX += (width - n) * 8;
                }

                for (n--; n >= 0; n--) {
                    DebugText_PutChar_8008C514(buf[n]);
                    width = 0;
                }
                break;
            case 'x':
                n = 0;
                u = va_arg(ap, u32);
                do {
                    d = u & 0xF;
                    buf[n++] = (d < 10) ? d + 0x10 : d + 0x17;
                    u >>= 4;
                } while (u != 0);

                for (n--; n >= 0; n--) {
                    DebugText_PutChar_8008C514(buf[n]);
                }
                break;
            case 's':
                s = va_arg(ap, s8 *);
                while (*s != 0) {
                    if (*s == '`') {
                        s++;
                        D_800DF8BC_debugTextColour = *s++ - '0';
                    }

                    DebugText_PutChar_8008C514(*s++ - 0x20);
                }
                break;
            case 'c':
                DebugText_PutChar_8008C514(va_arg(ap, s32) - 0x20);
                break;
            }
            break;
        default:
            DebugText_PutChar_8008C514(c - 0x20);
            break;
        }
    }

    p = D_800EC410_game.prim;
    p->len = 1;
    p->code = (D_800DF8C0_debugTextTpage & 0x9FF) | 0xE1000200;
    p->addr = ot->addr;
    ot->addr = (u32)p;
    D_800EC410_game.prim = p + 1;
}
