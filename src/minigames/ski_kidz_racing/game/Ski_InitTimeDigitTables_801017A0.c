#include "ctx.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
u16 D_8015DA18_secondsDigits[0x3E8];
u16 D_8015E1E8_ticksDigits[0x640];

void Ski_InitTimeDigitTables_801017A0(void) {
    s16 i;
    s16 rem;
    s16 val;
    u16 code;
    s16 t;
    s16 h;
    s16 r;

    for (i = 0; i < 1000; i++) {
        rem = i;
        code = 0;

        if (i >= 100) {
            code = (i / 100) * 256 + 0x100;
            rem = i % 100;
        }

        if (rem >= 10 || code != 0) {
            code |= (rem / 10) * 16 + 0x10;
            rem = rem % 10;
        }

        rem = rem + 1;
        val = code | rem;
        D_8015DA18_secondsDigits[i] = val;
    }

    for (i = 0; i < 1600; i++) {
        t = (i * 1000) / 1600;
        h = t / 100;
        r = t % 100;
        D_8015E1E8_ticksDigits[i] = ((h * 256) + 0x100) | ((r / 10) * 16 + 0x10) | (r % 10 + 1);
    }
}
