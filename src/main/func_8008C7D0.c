#include "ctx.h"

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
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    Mode *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxA;

typedef struct {
    u8 pad[0x82C2];
    s16 unk82C2;
} GfxB;

typedef union {
    GfxA a;
    GfxB b;
} Gfx;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_800DF898_t;

extern Gfx D_800EC410;
extern D_800DF898_t D_800DF898;
extern s32 D_800DF8BC;
extern s32 D_800DF8C0;

extern void func_8008C514(s32);

void func_8008C7D0(s8 *fmt, ...) {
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
    ot = &D_800EC410.a.buf[D_800EC410.a.bufIdx].ot[0x1000];
    if (D_800EC410.b.unk82C2 == 0) {
        return;
    }
    va_start(ap, fmt);
    D_800DF8C0 = 0x1F;
    D_800DF8BC = 0;
    i = 1;
    for (c = fmt[0]; c != 0; c = fmt[i++]) {
        switch (c) {
        case '\n':
            D_800DF898.unk8 = 0;
            D_800DF898.unkC++;
            break;
        case '`':
            D_800DF8BC = fmt[i++] - '0';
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
                    D_800DF898.unk8 += (width - n) * 8;
                }
                for (n--; n >= 0; n--) {
                    func_8008C514(buf[n]);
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
                    func_8008C514(buf[n]);
                }
                break;
            case 's':
                s = va_arg(ap, s8 *);
                while (*s != 0) {
                    if (*s == '`') {
                        s++;
                        D_800DF8BC = *s++ - '0';
                    }
                    func_8008C514(*s++ - 0x20);
                }
                break;
            case 'c':
                func_8008C514(va_arg(ap, s32) - 0x20);
                break;
            }
            break;
        default:
            func_8008C514(c - 0x20);
            break;
        }
    }
    p = D_800EC410.a.prim;
    p->len = 1;
    p->code = (D_800DF8C0 & 0x9FF) | 0xE1000200;
    p->addr = ot->addr;
    ot->addr = (u32)p;
    D_800EC410.a.prim = p + 1;
}
