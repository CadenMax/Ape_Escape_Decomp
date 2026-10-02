#include "ctx.h"
#include "textcursor.h"
#include "game.h"
#include "tag24.h"
static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} TpSprt;

typedef struct {
    u8 pad0[4];
    s16 monkeysCaught;                  // monkeys caught in the level
    u8 pad6[2];
    s16 levelMonkeys;                   // monkeys in the level
    u8 padA[4];
    s16 coinTotal;                      // coins in the level (level table byte 3; Specter Land sums 0x18-0x1D)
    u8 buf[8];
} Scratch;

extern Game D_800EC410_game;
extern TextCursor D_8013B9D8_textCursor;
extern void Briefing_DrawText_80139660(u8 *);
extern s32 Room_Level_80010CC0(s32);
extern s32 Save_LevelCoins_80098090(s32);

#define FMT(buf, N, M)                                  \
    do {                                                \
        s32 n_ = (N);                                   \
        s32 q_;                                         \
        s32 m_;                                         \
        q_ = n_ / 10;                                   \
        n_ = n_ % 10;                                   \
        buf[0] = q_ ? q_ + 0x6A : 0xFF;                 \
        buf[1] = n_ < 6 ? n_ + 0x6A : n_ + 0x74;        \
        m_ = (M);                                       \
        buf[2] = 0x8D;                                  \
        if (m_ >= 10) {                                 \
            q_ = m_ / 10;                               \
            m_ = m_ % 10;                               \
            buf[3] = q_ + 0x6A;                         \
            buf[4] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[5] = 0;                                 \
        } else {                                        \
            buf[3] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[4] = 0;                                 \
        }                                               \
    } while (0)
#define FMT2(buf, N, M)                                  \
    {                                                   \
        s32 n_ = (N);                                   \
        s32 q_;                                         \
        s32 m_;                                         \
        q_ = n_ / 10;                                   \
        n_ = n_ % 10;                                   \
        buf[0] = q_ ? q_ + 0x6A : 0xFF;                 \
        buf[1] = n_ < 6 ? n_ + 0x6A : n_ + 0x74;        \
        m_ = (M);                                       \
        buf[2] = 0x8D;                                  \
        if (m_ >= 10) {                                 \
            q_ = m_ / 10;                               \
            m_ = m_ % 10;                               \
            buf[3] = q_ + 0x6A;                         \
            buf[4] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[5] = 0;                                 \
        } else {                                        \
            buf[3] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[4] = 0;                                 \
        }                                               \
    }

void Briefing_DrawCounts_80138E04(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    TpSprt *p;
    u8 *buf;
    s16 n;

    n = sc->monkeysCaught;
    buf = sc->buf;
    FMT2(buf, n, sc->levelMonkeys);
    D_8013B9D8_textCursor.x = 0x40;
    D_8013B9D8_textCursor.y = 0xC8;
    Briefing_DrawText_80139660(buf);
    FMT(buf, Save_LevelCoins_80098090(Room_Level_80010CC0(D_800EC410_game.room)), sc->coinTotal);
    D_8013B9D8_textCursor.x = 0xB4;
    D_8013B9D8_textCursor.y = 0xC8;
    Briefing_DrawText_80139660(buf);
    p = D_800EC410_game.prim;
    p->len = 5;
    p->code = 0x65;
    p->mode = 0xE100023D;
    p->x = 0x94;
    p->u = 0x80;
    p->y = 0xC0;
    p->v = 0x60;
    p->clut = 0x7177;
    p->w = 0x20;
    p->h = 0x20;
    addp(D_8013B9D8_textCursor.ot, p);
    p++;
    p->mode = 0xE100022F;
    p->u = 0xA0;
    p->v = 0x40;
    p->len = 5;
    p->code = 0x65;
    p->x = 0x20;
    p->y = 0xC0;
    p->clut = 0x3A7F;
    p->w = 0x20;
    p->h = 0x20;
    addp(D_8013B9D8_textCursor.ot, p);
    p++;
    D_800EC410_game.prim = p;
}
