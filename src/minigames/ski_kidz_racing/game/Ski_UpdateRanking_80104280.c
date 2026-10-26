#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

extern u16 D_801403F8_raceFlags;
extern s16 D_80140380_player1Char;
extern s16 D_80140378_racerCount;
extern s16 D_801403B4_rankChangeTimer;
extern s16 D_80140346_curLap;
extern s16 D_801403B8_lapCount;
extern SkiTime D_80140384_lastLapTime;
extern s16 D_80140428_lapFlash[4];
extern s16 D_80179D38_rankOrder[];
extern SkiRacer D_80141E30_racers[];
extern SkiTime D_80179BB8_racerTimes[];
extern SkiTime D_80144E80_prevRacerTimes[];
extern s16 D_80179C48_timeFlash[];
extern SkiTime D_80142B18_lapTimes[];
extern s16 D_8015DA08_messageTimers[];
extern u8 D_801398B0_rankUpStr[];
extern u8 D_801398BC_rankDownStr[];
extern u8 D_80140284_banner4[];
extern s16 Ski_CompareRacers_80101F3C(SkiRacer *, SkiRacer *);
extern s16 Ski_CompareTime_8011ED9C(SkiTime *, SkiTime *);
extern s16 Ski_PlaySE_8011F2E0(s16 idx);
extern void Ski_PlayPlayerSE_8011E8FC(s16 idx, s16 se);
extern void Ski_ShowMessage_80101A6C(s16, u8 *, s16, s16);

static inline void ins(s16 i, s16 j) {
    s16 t;
    s16 k;
    t = D_80179D38_rankOrder[j];

    for (k = j; i < k; k--) {
        D_80179D38_rankOrder[k] = D_80179D38_rankOrder[k - 1];
    }

    D_80179D38_rankOrder[i] = t;
}

void Ski_UpdateRanking_80104280(void) {
    s16 prev[5];
    s16 mypos;
    s16 me;
    s16 i;
    s16 j;
    s16 k;
    s16 mine;
    SkiRacer *pi;
    u16 flags;

    if (!(D_801403F8_raceFlags & 0x88)) {
        mypos = 0;
        me = 0;

        if (!(D_801403F8_raceFlags & 0x400)) {
            me = D_80140380_player1Char;
        }

        for (i = 0; i < D_80140378_racerCount; i++) {
            prev[i] = D_80179D38_rankOrder[i];

            if (D_80179D38_rankOrder[i] == me) {
                mypos = i;
            }
        }

        for (i = 0; i < D_80140378_racerCount - 1; i++) {
            pi = &D_80141E30_racers[D_80179D38_rankOrder[i]];

            for (j = i + 1; j < D_80140378_racerCount; j++) {
                if (Ski_CompareRacers_80101F3C(pi, &D_80141E30_racers[D_80179D38_rankOrder[j]]) < 0) {
                    ins(i, j);
                }
            }
        }

        for (i = 0; i < D_80140378_racerCount; i++) {
            if (prev[i] != D_80179D38_rankOrder[i] && D_80179D38_rankOrder[i] == me && !(D_801403F8_raceFlags & 0x20)) {
                if (i < mypos) {
                    D_801403B4_rankChangeTimer = 10;
                }

                if (mypos < i) {
                    D_801403B4_rankChangeTimer = -0x7FF6;
                }
            }
        }

        if (D_801403B4_rankChangeTimer != 0) {
            D_801403B4_rankChangeTimer--;
            if (!(D_801403B4_rankChangeTimer & 0x7FFF)) {
                if (!(D_801403F8_raceFlags & 0x400)) {
                    if (D_801403B4_rankChangeTimer < 0) {
                        Ski_PlaySE_8011F2E0(5);
                    } else {
                        Ski_PlaySE_8011F2E0(4);
                    }
                } else {
                    Ski_PlayPlayerSE_8011E8FC(D_801403B4_rankChangeTimer < 0 ? 3 : 2, 4);
                }

                D_801403B4_rankChangeTimer = 0;
            }
        }

        k = (D_801403F8_raceFlags & 0x400) ? 0 : 2;
        if (D_80141E30_racers[D_80179D38_rankOrder[k]].flags & 0x4000) {
            D_801403F8_raceFlags |= 8;

            for (i = k + 1; i < 5; i++) {
                if (!(D_80141E30_racers[D_80179D38_rankOrder[i]].flags & 0x4000)) {
                    D_80141E30_racers[D_80179D38_rankOrder[i]].flags |= 0x2000;

                    if (k != 0 && D_80179D38_rankOrder[i] == D_80140380_player1Char) {
                        Ski_PlaySE_8011F2E0(9);
                    }
                }
            }
        }
    }

    flags = D_801403F8_raceFlags;
    if (flags & 2) {
        D_801403F8_raceFlags = flags & ~2;

        if (flags & 0x80) {
            mine = 0;

            for (j = 0; j < 5; j++) {
                prev[j] = D_80179D38_rankOrder[j];

                if (D_80179D38_rankOrder[j] == D_80140380_player1Char) {
                    mine = j;
                }
            }

            for (j = 0; j < 4; j++) {
                for (i = j + 1; i < 5; i++) {
                    if (Ski_CompareTime_8011ED9C(&D_80179BB8_racerTimes[D_80179D38_rankOrder[j]], &D_80179BB8_racerTimes[D_80179D38_rankOrder[i]]) > 0) {
                        ins(j, i);
                    }
                }
            }

            for (j = 0; j < 5; j++) {
                s16 id = D_80179D38_rankOrder[j];
                if (Ski_CompareTime_8011ED9C(&D_80144E80_prevRacerTimes[id], &D_80179BB8_racerTimes[id])) {
                    D_80144E80_prevRacerTimes[id] = D_80179BB8_racerTimes[id];
                    D_80179C48_timeFlash[id] = 0x100;
                }

                if (prev[j] != id) {
                    if (D_80179C48_timeFlash[id] < 0x80) {
                        D_80179C48_timeFlash[id] = 0x80;
                    }

                    if (D_80179D38_rankOrder[j] == D_80140380_player1Char) {
                        if (j < mine) {
                            Ski_ShowMessage_80101A6C(0, D_801398B0_rankUpStr, 0x100, 1);
                            Ski_PlaySE_8011F2E0(4);
                        }

                        if (mine < j) {
                            Ski_ShowMessage_80101A6C(0, D_801398BC_rankDownStr, 0x100, 1);
                            Ski_PlaySE_8011F2E0(5);
                        }
                    }
                }
            }
        }
    }

    D_80142B18_lapTimes[D_80140346_curLap] = D_80140384_lastLapTime;

    if (D_801403F8_raceFlags & 4) {
        D_80140428_lapFlash[D_80140346_curLap] = 0x100;
        D_801403F8_raceFlags &= ~4;

        if (!(D_80141E30_racers[D_80140380_player1Char].flags & 0x6000)) {
            if (++D_80140346_curLap >= D_801403B8_lapCount) {
                D_80140346_curLap = D_801403B8_lapCount - 1;

                for (k = 0; k < D_801403B8_lapCount - 1; k++) {
                    D_80142B18_lapTimes[k] = D_80142B18_lapTimes[k + 1];
                    D_80140428_lapFlash[k] = D_80140428_lapFlash[k + 1];
                }

                D_80142B18_lapTimes[k].ticks = 0;
                D_80142B18_lapTimes[k].seconds = 0;
                D_80140428_lapFlash[k] = 0;
            }

            Ski_PlaySE_8011F2E0(6);
        }

        if (D_801403F8_raceFlags & 0x80) {
            s16 v;
            Ski_PlaySE_8011F2E0(6);
            v = D_80141E30_racers[D_80140380_player1Char].lap;
            if (D_8015DA08_messageTimers[0] == 0 && v >= 3 && v < 9) {
                Ski_ShowMessage_80101A6C(0, D_80140284_banner4, -0x3D80, 0);
            }
        }
    }
}
