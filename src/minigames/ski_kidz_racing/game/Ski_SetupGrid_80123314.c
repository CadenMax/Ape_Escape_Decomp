#include "ctx.h"

extern u16 D_801403F8_raceFlags;
extern s16 D_8014050A_countdown;
extern s16 D_80179D58_gridOrder[];
extern s16 D_80179D38_rankOrder[];
extern s32 Ski_Rand_8011EF80(void);

void Ski_SetupGrid_80123314(void) {
    s16 i;
    s16 n;
    s16 a;
    s16 b;

    if (D_801403F8_raceFlags & 0x400) {
        n = i = 0;
        D_80179D58_gridOrder[0] = 0;
        D_80179D58_gridOrder[1] = 1;

        for (; i < 5; i++) {
            if (i >= 2) {
                while (n == D_80179D58_gridOrder[0] || n == D_80179D58_gridOrder[1]) {
                    n++;
                }

                D_80179D58_gridOrder[i] = n++;
            }

            D_80179D38_rankOrder[i] = D_80179D58_gridOrder[i];
        }
    } else if (D_801403F8_raceFlags & 0x20) {
        for (i = 0; i < 5; i++) {
            D_80179D38_rankOrder[i] = 4 - i;
        }

        for (i = 0; i < 30; i++) {
            a = (u8)Ski_Rand_8011EF80();
            a %= 5;
            b = (u8)Ski_Rand_8011EF80();
            n = D_80179D38_rankOrder[a];
            b %= 5;
            D_80179D38_rankOrder[a] = D_80179D38_rankOrder[b];
            D_80179D38_rankOrder[b] = n;
        }
    }

    D_8014050A_countdown = 200;
}
