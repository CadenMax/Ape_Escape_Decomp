#include "ctx.h"

extern u16 D_800BCEC0;
extern s16 D_800BCFD2;
extern s16 D_80179D58[];
extern s16 D_80179D38[];
extern s32 Ski_Rand_8011EF80(void);

void Ski_SetupGrid_80123314(void) {
    s16 i;
    s16 n;
    s16 a;
    s16 b;

    if (D_800BCEC0 & 0x400) {
        n = i = 0;
        D_80179D58[0] = 0;
        D_80179D58[1] = 1;
        for (; i < 5; i++) {
            if (i >= 2) {
                while (n == D_80179D58[0] || n == D_80179D58[1]) {
                    n++;
                }
                D_80179D58[i] = n++;
            }
            D_80179D38[i] = D_80179D58[i];
        }
    } else if (D_800BCEC0 & 0x20) {
        for (i = 0; i < 5; i++) {
            D_80179D38[i] = 4 - i;
        }
        for (i = 0; i < 30; i++) {
            a = (u8)Ski_Rand_8011EF80();
            a %= 5;
            b = (u8)Ski_Rand_8011EF80();
            n = D_80179D38[a];
            b %= 5;
            D_80179D38[a] = D_80179D38[b];
            D_80179D38[b] = n;
        }
    }
    D_800BCFD2 = 200;
}
