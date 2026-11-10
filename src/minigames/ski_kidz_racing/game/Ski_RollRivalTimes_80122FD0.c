// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_Ski_Rand_8011EF80
#define DECLARES_D_801404D8_fastestLapHolders
#include "ctx.h"
#include "ski.h"

// Declared as returning s32 (the definition returns s16): the shipped code in this file needs it.
s32 Ski_Rand_8011EF80(void);

// Declared as `s16 D_801404D8_fastestLapHolders[4]` (ski.h declares `s16 D_801404D8_fastestLapHolders[3]`): the shipped
// code in this file needs it.
extern s16 D_801404D8_fastestLapHolders[4];

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
SkiTime D_80139AC0_rivalTimes[][10] = {
    {
        { 23, 0 }, { 22, 0 }, { 21, 800 }, { 21, 0 }, { 20, 800 }, { 22, 800 }, { 21, 800 }, { 24, 0 }, { 28, 0 },
        { 40, 0 },
    },
    {
        { 23, 0 }, { 22, 0 }, { 21, 0 }, { 20, 0 }, { 20, 800 }, { 23, 0 }, { 22, 800 }, { 27, 0 }, { 30, 0 },
        { 38, 0 },
    },
    {
        { 53, 0 }, { 51, 0 }, { 49, 0 }, { 47, 800 }, { 48, 0 }, { 55, 0 }, { 54, 0 }, { 99, 0 }, { 99, 0 },
        { 99, 0 },
    },
};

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

    if (D_8014040C_options & SKI_OPTION_EVERY_COURSE_WON) {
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
