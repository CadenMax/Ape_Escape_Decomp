#include "ctx.h"

typedef struct XStep24 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} XStep24;

extern void Hud_DrawDigit_8005F7A0(XStep24 *arg0, s32 arg1, s32 arg2);

// Draws a number (up to 4 digits, no leading zeros) with Hud_DrawDigit.
// x is a screen x, typed as a pointer to a 24-byte struct so that x++ steps 24 pixels.
void Hud_DrawNumber_8005F8AC(XStep24 *x, s32 y, s32 value) {
    s32 div;

    div = 1000;
    do {
        if ((value >= div) || (div == 1)) {
            Hud_DrawDigit_8005F7A0(x, y, value / div);
            x++;
        }

        value = value % div;
        div = div / 10;
    } while (div > 0);
}
