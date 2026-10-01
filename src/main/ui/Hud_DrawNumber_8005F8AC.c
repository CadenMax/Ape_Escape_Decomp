#include "ctx.h"

typedef struct Unk8005F7A0 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} Unk8005F7A0;

extern void Hud_DrawDigit_8005F7A0(Unk8005F7A0 *arg0, s32 arg1, s32 arg2);

// Draws a number (up to 4 digits, no leading zeros) with Hud_DrawDigit.
void Hud_DrawNumber_8005F8AC(Unk8005F7A0 *x, s32 y, s32 value) {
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
