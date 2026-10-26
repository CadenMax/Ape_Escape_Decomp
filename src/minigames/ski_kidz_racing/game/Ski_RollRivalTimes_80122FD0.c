// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Ski_Rand_8011EF80
#include "ctx.h"
#include "ski.h"

// Declared as returning s32 (the definition returns s16): the shipped code in this file needs it.
s32 Ski_Rand_8011EF80(void);

extern u16 D_8014040C_options;
extern s16 D_8014043A_course;
extern s16 D_80140380_player1Char;
extern s16 D_801404D8_fastestLapHolders[4];
extern s16 D_80139AB4_rivalTypesUnlocked[];
extern s16 D_80139A94_rivalTypes[][5];
extern SkiTime D_80139AC0_rivalTimes[][10];
extern SkiTime D_80179BB8_racerTimes[];
extern SkiTime D_80179D68_fastestLapTimes[];
extern s16 D_80179D38_rankOrder[];
extern s16 D_80179C48_timeFlash[];
extern s16 D_80179D58_gridOrder[];

void Ski_RollRivalTimes_80122FD0(void) {
    s16 i;
    s16 j;
    s16 *tbl;
    SkiTime *p;
    SkiTime *q;
    s32 r;
    s32 r2;
    s16 t;
    s16 *ip;
    s16 *jp;
    s16 tmp;

    if (D_8014040C_options & 0x4000) {
        tbl = D_80139AB4_rivalTypesUnlocked;
    } else {
        tbl = D_80139A94_rivalTypes[D_8014043A_course];
    }

    for (i = 0; i < 5; i++) {
        if (i == D_80140380_player1Char) {
            D_80179BB8_racerTimes[i].seconds = 0x3E8;
            D_80179BB8_racerTimes[i].ticks = 0;
        } else {
            p = &D_80179BB8_racerTimes[i];
            *p = D_80139AC0_rivalTimes[D_8014043A_course][tbl[i]];
            r = Ski_Rand_8011EF80();
            r2 = Ski_Rand_8011EF80();
            r &= 0xFFF;
            r += r2 & 0xFFF;
            t = p->ticks - 0x640;
            p->ticks = t + (r * 3200) / 0x2000;
            if ((u16)p->ticks >= 0x640) {
                q = p;
                do {
                    if (q->ticks < 0) {
                        q->ticks += 0x640;
                        q->seconds -= 1;
                    } else {
                        q->ticks -= 0x640;
                        q->seconds += 1;
                    }
                } while ((u16)q->ticks >= 0x640);
            }
        }

        if (Ski_CompareTime_8011ED9C(&D_80179D68_fastestLapTimes[D_8014043A_course], &D_80179BB8_racerTimes[i]) > 0) {
            D_80179D68_fastestLapTimes[D_8014043A_course] = D_80179BB8_racerTimes[i];
            D_801404D8_fastestLapHolders[D_8014043A_course] = i;
        }

        D_80179D38_rankOrder[i] = i;
        D_80179C48_timeFlash[i] = 0;
    }

    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            ip = &D_80179D38_rankOrder[i];
            jp = &D_80179D38_rankOrder[j];
            if (Ski_CompareTime_8011ED9C(&D_80179BB8_racerTimes[*ip], &D_80179BB8_racerTimes[*jp]) > 0) {
                tmp = *ip;
                *ip = *jp;
                *jp = tmp;
            }
        }
    }

    for (i = 0; i < 5; i++) {
        D_80179D58_gridOrder[i] = D_80179D38_rankOrder[i];
    }
}
