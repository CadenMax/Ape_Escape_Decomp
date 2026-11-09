// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_Rand_80111D38
#include "ctx.h"
#include "boxing.h"

// Declared as returning s32 (the definition returns s16): the shipped code in this file needs it.
s32 Boxing_Rand_80111D38(void);

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_8012EDF8_strengthTable[] = { 1, 1, 5, 0, 0, 6, 3, 3, 4, 2, 3, 1, 4, 4, 6, 5, 5, 6, 2, 0 };

void Boxing_BuildLadder_80117648(s16 playerId) {
    s16 ids[20];
    s16 keys[20];
    s16 i;
    s16 k;
    s16 r;
    s16 r2;
    s16 x;
    BoxingLadderSlot *p;

    for (i = 0; i < 20; i++) {
        k = 0x100 - (D_8012EDF8_strengthTable[i] << 8) / 6;
        ids[i] = i;
        r = Boxing_Rand_80111D38();
        r2 = Boxing_Rand_80111D38();
        keys[i] = k + (s16)((r & 0x3F) + (r2 & 0x3F) + 0x400) - 0x3F;
    }

    for (i = 0; i < 19; i++) {
        for (k = i + 1; k < 20; k++) {
            if (keys[i] > keys[k]) {
                x = ids[i];
                ids[i] = ids[k];
                ids[k] = x;
                x = keys[i];
                keys[i] = keys[k];
                keys[k] = x;
            }
        }
    }

    for (i = 0; i < 5; i++) {
        k = (i * 19) / 4;
        if (ids[k] == playerId) {
            k -= (k != 0) ? 1 : -1;
        }

        D_80147770_ladder[i].id = ids[k];
    }

    for (i = 0; i < 5; i++) {
        r = Boxing_Rand_80111D38();
        r2 = Boxing_Rand_80111D38();
        r &= 3;
        k = ((5 - i) * 5 + r + (r2 & 3) - 3) / 4;
        if (k <= 0) {
            k = 1;
        }

        if (k >= 10) {
            k = 9;
        }

        p = &D_80147770_ladder[i];
        p->win = k;
        x = (k * (i + 4)) / 10 + (Boxing_Rand_80111D38() & 3) - 2;
        if (x < 0) {
            x = 0;
        }

        if (k < x) {
            x = k;
        }

        p->kos = k - x;
        r = Boxing_Rand_80111D38();
        r2 = Boxing_Rand_80111D38();
        r &= 3;
        r += r2 & 3;
        r -= 3;
        k = r;

        if (r < 0) {
            k = 0;
        }

        p->lose = k;
    }

    D_80147770_ladder[5].id = playerId;
    D_80147770_ladder[5].win = 0;
    D_80147770_ladder[5].lose = 0;
    D_80147770_ladder[5].kos = 0;
}
