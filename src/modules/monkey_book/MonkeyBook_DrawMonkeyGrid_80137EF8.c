#include "ctx.h"
#include "game.h"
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
    s16 active;
    s16 id;
    void *ptr;
} Slot;

extern s16 D_801391B0_cursor;
extern s16 D_801391B4_monkeyCount;
extern s16 D_801391BA_stageIdx;
extern s16 D_801391BC_furthestStage;
extern s16 D_801391BE_stageSlide;
extern u8 D_80139200_stageOrder[];
extern Slot D_80139368_monkeyList[];
extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

s32 MonkeyBook_DrawMonkeyGrid_80137EF8(void) {
    u8 *p;
    Sprt *s;
    s32 off;
    s32 i;
    s32 j;
    Slot *slot;

    p = D_800EC414_gamePrim;

    if (D_801391BE_stageSlide == 0) {
        off = 0;
    } else if (D_801391BE_stageSlide >= 16) {
        off = (D_801391BE_stageSlide - 30) * 24;
    } else if (D_801391BE_stageSlide < -15) {
        off = (30 - abs(D_801391BE_stageSlide)) * 24;
    } else {
        off = D_801391BE_stageSlide * 24;
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            if (i * 8 + j >= D_801391B4_monkeyCount) {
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
            slot = &D_80139368_monkeyList[i * 8 + j];
            if (slot->active == 0) {
                s->u0 = (D_800EC410_game.frame & 1) * 32 + 0x40;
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

            addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
            p += sizeof(Sprt);
        }
    }
done:
    p[3] = 1;
    ((DrMode *)p)->code = 0xE1000287;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p += sizeof(DrMode);

    if (D_801391BE_stageSlide == 0) {
        s = (Sprt *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9D;
        s->x0 = (s16)(D_801391B0_cursor % 8) * 42 + 15;
        s->y0 = (D_801391B0_cursor / 8) * 48 + 0x3C;
        s->w = 0x30;
        s->h = 0x30;
        s->u0 = 0;
        s->v0 = 0x80;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
        p += sizeof(Sprt);
    }

    if (D_801391BA_stageIdx > 0) {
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
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
        p += sizeof(Sprt);
    }

    if (D_80139200_stageOrder[D_801391BA_stageIdx] < D_801391BC_furthestStage) {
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
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
        p += sizeof(Sprt);
    }

    p[3] = 1;
    ((DrMode *)p)->code = 0xE1000207;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p += sizeof(DrMode);
    D_800EC410_game.prim = p;
    return 0;
}
