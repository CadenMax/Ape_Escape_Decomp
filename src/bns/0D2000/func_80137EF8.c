#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u32 tag;
    u32 code;
} DrMode;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    s16 active;
    s16 id;
    void *ptr;
} Slot;

extern s16 D_801391B0;
extern s16 D_801391B4;
extern s16 D_801391BA;
extern s16 D_801391BC;
extern s16 D_801391BE;
extern u8 D_80139200[];
extern Slot D_80139368[];
extern GfxCtx D_800EC410;
extern u8 *D_800EC414;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

s32 func_80137EF8(void) {
    u8 *p;
    Sprt *s;
    s32 off;
    s32 i;
    s32 j;
    Slot *slot;

    p = D_800EC414;
    if (D_801391BE == 0) {
        off = 0;
    } else if (D_801391BE >= 16) {
        off = (D_801391BE - 30) * 24;
    } else if (D_801391BE < -15) {
        off = (30 - abs(D_801391BE)) * 24;
    } else {
        off = D_801391BE * 24;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            if (i * 8 + j >= D_801391B4) {
                goto done;
            }
            s = (Sprt *)p;
            *((u8 *)s + 3) = 4;
            s->code = 0x65;
            s->clut = 0x3FDC;
            s->x0 = j * 42 + (s16)(off + 24);
            s->y0 = i * 48 + 0x49;
            s->w = 0x20;
            s->h = 0x1E;
            slot = &D_80139368[i * 8 + j];
            if (slot->active == 0) {
                s->u0 = (D_800EC410.unk0 & 1) * 32 + 0x40;
                s->v0 = 0x3C;
            } else {
                switch (slot->id) {
                case 0:
                    s->u0 = 0x60;
                    s->v0 = 0;
                    break;
                case 0x40:
                    s->u0 = 0x20;
                    s->v0 = 0x1E;
                    break;
                case 0x80:
                    s->u0 = 0x20;
                    s->v0 = 0;
                    break;
                case 0xC0:
                    s->u0 = 0x40;
                    s->v0 = 0;
                    break;
                case 0x100:
                    s->u0 = 0x20;
                    s->v0 = 0x3C;
                    break;
                case 0x140:
                    s->u0 = 0x40;
                    s->v0 = 0x1E;
                    break;
                case 0x180:
                    s->u0 = 0x60;
                    s->v0 = 0x1E;
                    break;
                }
            }
            addp(D_800EC410.buf[D_800EC410.bufIdx].ot, p);
            p += sizeof(Sprt);
        }
    }
done:
    p[3] = 1;
    ((DrMode *)p)->code = 0xE1000287;
    addp(D_800EC410.buf[D_800EC410.bufIdx].ot, p);
    p += sizeof(DrMode);
    if (D_801391BE == 0) {
        s = (Sprt *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9D;
        s->x0 = (s16)(D_801391B0 % 8) * 42 + 15;
        s->y0 = (D_801391B0 / 8) * 48 + 0x3C;
        s->w = 0x30;
        s->h = 0x30;
        s->u0 = 0;
        s->v0 = 0x80;
        addp(D_800EC410.buf[D_800EC410.bufIdx].ot, p);
        p += sizeof(Sprt);
    }
    if (D_801391BA > 0) {
        s = (Sprt *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9E;
        s->x0 = 0x12;
        s->y0 = 0xE0;
        s->w = 0x20;
        s->h = 0x10;
        s->u0 = 0;
        s->v0 = 0x40;
        addp(D_800EC410.buf[D_800EC410.bufIdx].ot, p);
        p += sizeof(Sprt);
    }
    if (D_80139200[D_801391BA] < D_801391BC) {
        s = (Sprt *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9E;
        s->x0 = 0x146;
        s->y0 = 0xE0;
        s->w = 0x20;
        s->h = 0x10;
        s->u0 = 0;
        s->v0 = 0x30;
        addp(D_800EC410.buf[D_800EC410.bufIdx].ot, p);
        p += sizeof(Sprt);
    }
    p[3] = 1;
    ((DrMode *)p)->code = 0xE1000207;
    addp(D_800EC410.buf[D_800EC410.bufIdx].ot, p);
    p += sizeof(DrMode);
    D_800EC410.prim = p;
    return 0;
}
