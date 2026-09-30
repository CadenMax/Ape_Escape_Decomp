#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
} P2;

typedef struct {
    u8 pad0[0x34];
    u16 unk34;
    u8 pad36[0x1A];
    s16 unk50;
    u8 pad52[0x2E];
} Obj;

extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCE48_player1Char;
extern s16 D_800BCE40_racerCount;
extern s16 D_800BCE7C_rankChangeTimer;
extern s16 D_800BCE0E_curLap;
extern s16 D_800BCE80_lapCount;
extern P2 D_800BCE4C_lapTimer;
extern s16 D_800BCEF0_lapFlash[4];
extern s16 D_80179D38_rankOrder[];
extern Obj D_80141E30_racers[];
extern P2 D_80179BB8_racerTimes[];
extern P2 D_80144E80[];
extern s16 D_80179C48_timeFlash[];
extern P2 D_80142B18_lapTimes[];
extern s16 D_8015DA08_messageTimers[];
extern u8 D_801398B0_rankUpStr[];
extern u8 D_801398BC_rankDownStr[];
extern u8 D_80140284[];
extern s16 Ski_CompareRacers_80101F3C(Obj *, Obj *);
extern s16 Ski_CompareTime_8011ED9C(P2 *, P2 *);
extern void Ski_PlaySE_8011F2E0(s32);
extern void Ski_PlayPlayerSE_8011E8FC(s32, s32);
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
    s16 t;
    s16 mine;
    Obj *pi;
    u16 flags;

    if (!(D_800BCEC0_raceFlags & 0x88)) {
        mypos = 0;
        me = 0;
        if (!(D_800BCEC0_raceFlags & 0x400)) {
            me = D_800BCE48_player1Char;
        }
        for (i = 0; i < D_800BCE40_racerCount; i++) {
            prev[i] = D_80179D38_rankOrder[i];
            if (D_80179D38_rankOrder[i] == me) {
                mypos = i;
            }
        }
        for (i = 0; i < D_800BCE40_racerCount - 1; i++) {
            pi = &D_80141E30_racers[D_80179D38_rankOrder[i]];
            for (j = i + 1; j < D_800BCE40_racerCount; j++) {
                if (Ski_CompareRacers_80101F3C(pi, &D_80141E30_racers[D_80179D38_rankOrder[j]]) < 0) {
                    ins(i, j);
                }
            }
        }
        for (i = 0; i < D_800BCE40_racerCount; i++) {
            if (prev[i] != D_80179D38_rankOrder[i] && D_80179D38_rankOrder[i] == me && !(D_800BCEC0_raceFlags & 0x20)) {
                if (i < mypos) {
                    D_800BCE7C_rankChangeTimer = 10;
                }
                if (mypos < i) {
                    D_800BCE7C_rankChangeTimer = -0x7FF6;
                }
            }
        }
        if (D_800BCE7C_rankChangeTimer != 0) {
            D_800BCE7C_rankChangeTimer--;
            if (!(D_800BCE7C_rankChangeTimer & 0x7FFF)) {
                if (!(D_800BCEC0_raceFlags & 0x400)) {
                    if (D_800BCE7C_rankChangeTimer < 0) {
                        Ski_PlaySE_8011F2E0(5);
                    } else {
                        Ski_PlaySE_8011F2E0(4);
                    }
                } else {
                    Ski_PlayPlayerSE_8011E8FC(D_800BCE7C_rankChangeTimer < 0 ? 3 : 2, 4);
                }
                D_800BCE7C_rankChangeTimer = 0;
            }
        }
        k = (D_800BCEC0_raceFlags & 0x400) ? 0 : 2;
        if (D_80141E30_racers[D_80179D38_rankOrder[k]].unk34 & 0x4000) {
            D_800BCEC0_raceFlags |= 8;
            for (i = k + 1; i < 5; i++) {
                if (!(D_80141E30_racers[D_80179D38_rankOrder[i]].unk34 & 0x4000)) {
                    D_80141E30_racers[D_80179D38_rankOrder[i]].unk34 |= 0x2000;
                    if (k != 0 && D_80179D38_rankOrder[i] == D_800BCE48_player1Char) {
                        Ski_PlaySE_8011F2E0(9);
                    }
                }
            }
        }
    }
    flags = D_800BCEC0_raceFlags;
    if (flags & 2) {
        D_800BCEC0_raceFlags = flags & ~2;
        if (flags & 0x80) {
            mine = 0;
            for (j = 0; j < 5; j++) {
                prev[j] = D_80179D38_rankOrder[j];
                if (D_80179D38_rankOrder[j] == D_800BCE48_player1Char) {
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
                if (Ski_CompareTime_8011ED9C(&D_80144E80[id], &D_80179BB8_racerTimes[id])) {
                    D_80144E80[id] = D_80179BB8_racerTimes[id];
                    D_80179C48_timeFlash[id] = 0x100;
                }
                if (prev[j] != id) {
                    if (D_80179C48_timeFlash[id] < 0x80) {
                        D_80179C48_timeFlash[id] = 0x80;
                    }
                    if (D_80179D38_rankOrder[j] == D_800BCE48_player1Char) {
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
    D_80142B18_lapTimes[D_800BCE0E_curLap] = D_800BCE4C_lapTimer;
    if (D_800BCEC0_raceFlags & 4) {
        D_800BCEF0_lapFlash[D_800BCE0E_curLap] = 0x100;
        D_800BCEC0_raceFlags &= ~4;
        if (!(D_80141E30_racers[D_800BCE48_player1Char].unk34 & 0x6000)) {
            if (++D_800BCE0E_curLap >= D_800BCE80_lapCount) {
                D_800BCE0E_curLap = D_800BCE80_lapCount - 1;
                for (k = 0; k < D_800BCE80_lapCount - 1; k++) {
                    D_80142B18_lapTimes[k] = D_80142B18_lapTimes[k + 1];
                    D_800BCEF0_lapFlash[k] = D_800BCEF0_lapFlash[k + 1];
                }
                D_80142B18_lapTimes[k].b = 0;
                D_80142B18_lapTimes[k].a = 0;
                D_800BCEF0_lapFlash[k] = 0;
            }
            Ski_PlaySE_8011F2E0(6);
        }
        if (D_800BCEC0_raceFlags & 0x80) {
            s16 v;
            Ski_PlaySE_8011F2E0(6);
            v = D_80141E30_racers[D_800BCE48_player1Char].unk50;
            if (D_8015DA08_messageTimers[0] == 0 && v >= 3 && v < 9) {
                Ski_ShowMessage_80101A6C(0, D_80140284, -0x3D80, 0);
            }
        }
    }
}
