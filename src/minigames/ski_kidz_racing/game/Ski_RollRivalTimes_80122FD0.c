#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
} Pair;

extern u16 D_800BCED4_options;
extern s16 D_800BCF02_course;
extern s16 D_800BCE48_player1Char;
extern s16 D_800BCFA0_fastestLapHolders[4];
extern s16 D_80139AB4_rivalOrderHard[];
extern s16 D_80139A94_rivalOrder[][5];
extern Pair D_80139AC0_rivalTimes[][10];
extern Pair D_80179BB8_racerTimes[];
extern Pair D_80179D68_fastestLapTimes[];
extern s16 D_80179D38_rankOrder[];
extern s16 D_80179C48_timeFlash[];
extern s16 D_80179D58_gridOrder[];
extern s32 Ski_Rand_8011EF80(void);
extern s32 Ski_CompareTime_8011ED9C(Pair *, Pair *);

void Ski_RollRivalTimes_80122FD0(void) {
    s16 i;
    s16 j;
    s16 *tbl;
    Pair *p;
    Pair *q;
    s32 r;
    s32 r2;
    s16 t;
    s16 *ip;
    s16 *jp;
    s16 tmp;

    if (D_800BCED4_options & 0x4000) {
        tbl = D_80139AB4_rivalOrderHard;
    } else {
        tbl = D_80139A94_rivalOrder[D_800BCF02_course];
    }
    for (i = 0; i < 5; i++) {
        if (i == D_800BCE48_player1Char) {
            D_80179BB8_racerTimes[i].a = 0x3E8;
            D_80179BB8_racerTimes[i].b = 0;
        } else {
            p = &D_80179BB8_racerTimes[i];
            *p = D_80139AC0_rivalTimes[D_800BCF02_course][tbl[i]];
            r = Ski_Rand_8011EF80();
            r2 = Ski_Rand_8011EF80();
            r &= 0xFFF;
            r += r2 & 0xFFF;
            t = p->b - 0x640;
            p->b = t + (r * 3200) / 0x2000;
            if ((u16)p->b >= 0x640) {
                q = p;
                do {
                    if (q->b < 0) {
                        q->b += 0x640;
                        q->a -= 1;
                    } else {
                        q->b -= 0x640;
                        q->a += 1;
                    }
                } while ((u16)q->b >= 0x640);
            }
        }
        if ((s16)Ski_CompareTime_8011ED9C(&D_80179D68_fastestLapTimes[D_800BCF02_course], &D_80179BB8_racerTimes[i]) > 0) {
            D_80179D68_fastestLapTimes[D_800BCF02_course] = D_80179BB8_racerTimes[i];
            D_800BCFA0_fastestLapHolders[D_800BCF02_course] = i;
        }
        D_80179D38_rankOrder[i] = i;
        D_80179C48_timeFlash[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            ip = &D_80179D38_rankOrder[i];
            jp = &D_80179D38_rankOrder[j];
            if ((s16)Ski_CompareTime_8011ED9C(&D_80179BB8_racerTimes[*ip], &D_80179BB8_racerTimes[*jp]) > 0) {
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
