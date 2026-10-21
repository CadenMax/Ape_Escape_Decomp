#include "ctx.h"
#include "game.h"

typedef struct Fade {
    u8 state;                           // 0 = hidden, 5 = closing (8 frames: fades, flattening while it widens), else showing: the digit from Countdown_SetDigit, or 1 (SetDigit's wide 0x9F cell after the digits, which reads "START!" when the countdown reaches 0 (seen in PCSX-Redux, in-game tests round 14), or the coin)
    u8 timer;                           // frames left in the current state; 0x10 for a digit, 0x18 for the coin, 8 when closing
    s16 extraSize;                      // size term: 0xFA at start, halved each frame and per copy; showing: added to the quad w/h; closing (state 5): reset to 0xFF and width = (0xFF - it) * 2 + 0x100
    u8 u;                               // texture u of the image
    u8 v;                               // texture v of the image
    u8 w;                               // image width in texels (also the base quad width)
    u8 h;                               // image height in texels (also the base quad height)
    u16 clut;                           // CLUT word of the POLY_FT4
    u16 tpage;                          // tpage word of the POLY_FT4
} Fade;

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct Poly {
    u32 addr : 24;
    u32 len : 8;
    u32 rgbc;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad1E;
    u32 xy3;
    u16 uv3;
    u16 pad26;
} Poly;

extern u8 D_800B2972_coinRiseTimer;
extern Fade D_800E0880_countdown;
extern Game D_800EC410_game;
extern s32 Stage_IsTimed_80097758(void);

void Countdown_Draw_800984C8(void) {
    Fade *f;
    Poly *p;
    OTag *ot;
    s32 flag;
    s32 n;
    s32 sz;
    s32 w;
    s32 h;
    s32 col;
    s32 x;
    s32 y;

    flag = 0;

    if (D_800B2972_coinRiseTimer != 0) {
        flag = 1;
    } else if (Stage_IsTimed_80097758() == 0) {
        return;
    }

    if (D_800E0880_countdown.state == 0) {
        return;
    }

    if (--D_800E0880_countdown.timer == 0) {
        if (D_800E0880_countdown.state == 5) {
            D_800E0880_countdown.state = 0;
            return;
        }

        D_800E0880_countdown.state = 5;
        D_800E0880_countdown.timer = 8;
        D_800E0880_countdown.extraSize = 0xFF;
    }

    n = 4;
    sz = D_800E0880_countdown.extraSize;
    p = D_800EC410_game.prim;
    ot = (OTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    do {
        f = &D_800E0880_countdown;

        if (D_800E0880_countdown.state == 5) {
            w = (0xFF - sz) * 2 + 0x100;
            col = f->timer * 8 + 0x40;
            n = 0;
            h = (f->timer >> 1) + 1;
        } else {
            col = 0x80 - f->timer * 8;

            if (!flag) {
                w = f->w + sz;
                h = f->h + sz;
            } else {
                w = f->w * 2 + sz;
                h = ((f->h * 3) >> 1) + sz;
            }
        }

        if (flag) {
            col = 0xC4;
        }

        p->len = 9;
        p->rgbc = (col << 16) | (col << 8) | col | 0x2E000000;
        x = 0xC0 - w / 2;
        y = 0x80 - h / 2;
        p->xy0 = (y << 16) | (x & 0xFFFF);
        p->xy1 = (y << 16) | ((x + w) & 0xFFFF);
        p->xy2 = ((y + h) << 16) | (x & 0xFFFF);
        p->xy3 = ((y + h) << 16) | ((x + w) & 0xFFFF);
        p->uv0 = (D_800E0880_countdown.v << 8) | D_800E0880_countdown.u | (D_800E0880_countdown.clut << 16);
        p->uv1 = (D_800E0880_countdown.v << 8) | (D_800E0880_countdown.u + D_800E0880_countdown.w) | (D_800E0880_countdown.tpage << 16);
        p->uv2 = D_800E0880_countdown.u | ((D_800E0880_countdown.v + D_800E0880_countdown.h) << 8);
        p->uv3 = ((D_800E0880_countdown.v + D_800E0880_countdown.h) << 8) | (D_800E0880_countdown.u + D_800E0880_countdown.w);
        sz >>= 1;
        p->addr = ot->addr;
        ot->addr = (u32)p;
        p++;

        if (sz == 0) {
            break;
        }
    } while (--n > 0);

    D_800EC410_game.prim = p;
    D_800E0880_countdown.extraSize >>= 1;
}
