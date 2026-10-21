#include "ctx.h"

typedef struct UnkStruct800E0880 {
    s8  state;                          // 0 = hidden, 5 = closing (8 frames: fades, flattening while it widens), else showing: the digit from Countdown_SetDigit, or 1 (SetDigit's wide 0x9F cell after the digits, or the coin; that the wide cell reads GO is unverified)
    u8  timer;                          // frames left in the current state; 0x10 for a digit, 0x18 for the coin, 8 when closing
    s16 extraSize;                      // size term: 0xFA at start, halved each frame and per copy; showing: added to the quad w/h; closing (state 5): reset to 0xFF and width = (0xFF - it) * 2 + 0x100
    u8  u;                              // texture u of the image
    u8  v;                              // texture v of the image
    u8  w;                              // image width in texels (also the base quad width)
    u8  h;                              // image height in texels (also the base quad height)
    s16 clut;                           // CLUT word of the POLY_FT4
    s16 tpage;                          // tpage word of the POLY_FT4
} UnkStruct800E0880;

extern UnkStruct800E0880 D_800E0880_countdown;

void Countdown_SetDigit_80098410(s32 digit) {
    D_800E0880_countdown.state = digit;
    D_800E0880_countdown.timer = 0x10;
    D_800E0880_countdown.extraSize = 0xFA;
    D_800E0880_countdown.u = (digit - 2) << 5;
    D_800E0880_countdown.v = 0x60;
    D_800E0880_countdown.w = 0x1F;
    D_800E0880_countdown.h = 0x1F;
    D_800E0880_countdown.clut = 0x7DAD;
    D_800E0880_countdown.tpage = 0x3B;

    if (digit == 1) {
        D_800E0880_countdown.u = 0x60;
        D_800E0880_countdown.w = 0x9F;
    }
}
