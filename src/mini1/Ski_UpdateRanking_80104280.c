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

extern u16 D_800BCEC0;
extern s16 D_800BCE48;
extern s16 D_800BCE40;
extern s16 D_800BCE7C;
extern s16 D_800BCE0E;
extern s16 D_800BCE80;
extern P2 D_800BCE4C;
extern s16 D_800BCEF0[4];
extern s16 D_80179D38[];
extern Obj D_80141E30[];
extern P2 D_80179BB8[];
extern P2 D_80144E80[];
extern s16 D_80179C48[];
extern P2 D_80142B18[];
extern s16 D_8015DA08[];
extern u8 D_801398B0[];
extern u8 D_801398BC[];
extern u8 D_80140284[];
extern s16 Ski_CompareRacers_80101F3C(Obj *, Obj *);
extern s16 Ski_CompareTime_8011ED9C(P2 *, P2 *);
extern void Ski_PlaySE_8011F2E0(s32);
extern void Ski_PlayPlayerSE_8011E8FC(s32, s32);
extern void Ski_ShowMessage_80101A6C(s16, u8 *, s16, s16);

static inline void ins(s16 i, s16 j) {
    s16 t;
    s16 k;
    t = D_80179D38[j];
    for (k = j; i < k; k--) {
        D_80179D38[k] = D_80179D38[k - 1];
    }
    D_80179D38[i] = t;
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

    if (!(D_800BCEC0 & 0x88)) {
        mypos = 0;
        me = 0;
        if (!(D_800BCEC0 & 0x400)) {
            me = D_800BCE48;
        }
        for (i = 0; i < D_800BCE40; i++) {
            prev[i] = D_80179D38[i];
            if (D_80179D38[i] == me) {
                mypos = i;
            }
        }
        for (i = 0; i < D_800BCE40 - 1; i++) {
            pi = &D_80141E30[D_80179D38[i]];
            for (j = i + 1; j < D_800BCE40; j++) {
                if (Ski_CompareRacers_80101F3C(pi, &D_80141E30[D_80179D38[j]]) < 0) {
                    ins(i, j);
                }
            }
        }
        for (i = 0; i < D_800BCE40; i++) {
            if (prev[i] != D_80179D38[i] && D_80179D38[i] == me && !(D_800BCEC0 & 0x20)) {
                if (i < mypos) {
                    D_800BCE7C = 10;
                }
                if (mypos < i) {
                    D_800BCE7C = -0x7FF6;
                }
            }
        }
        if (D_800BCE7C != 0) {
            D_800BCE7C--;
            if (!(D_800BCE7C & 0x7FFF)) {
                if (!(D_800BCEC0 & 0x400)) {
                    if (D_800BCE7C < 0) {
                        Ski_PlaySE_8011F2E0(5);
                    } else {
                        Ski_PlaySE_8011F2E0(4);
                    }
                } else {
                    Ski_PlayPlayerSE_8011E8FC(D_800BCE7C < 0 ? 3 : 2, 4);
                }
                D_800BCE7C = 0;
            }
        }
        k = (D_800BCEC0 & 0x400) ? 0 : 2;
        if (D_80141E30[D_80179D38[k]].unk34 & 0x4000) {
            D_800BCEC0 |= 8;
            for (i = k + 1; i < 5; i++) {
                if (!(D_80141E30[D_80179D38[i]].unk34 & 0x4000)) {
                    D_80141E30[D_80179D38[i]].unk34 |= 0x2000;
                    if (k != 0 && D_80179D38[i] == D_800BCE48) {
                        Ski_PlaySE_8011F2E0(9);
                    }
                }
            }
        }
    }
    flags = D_800BCEC0;
    if (flags & 2) {
        D_800BCEC0 = flags & ~2;
        if (flags & 0x80) {
            mine = 0;
            for (j = 0; j < 5; j++) {
                prev[j] = D_80179D38[j];
                if (D_80179D38[j] == D_800BCE48) {
                    mine = j;
                }
            }
            for (j = 0; j < 4; j++) {
                for (i = j + 1; i < 5; i++) {
                    if (Ski_CompareTime_8011ED9C(&D_80179BB8[D_80179D38[j]], &D_80179BB8[D_80179D38[i]]) > 0) {
                        ins(j, i);
                    }
                }
            }
            for (j = 0; j < 5; j++) {
                s16 id = D_80179D38[j];
                if (Ski_CompareTime_8011ED9C(&D_80144E80[id], &D_80179BB8[id])) {
                    D_80144E80[id] = D_80179BB8[id];
                    D_80179C48[id] = 0x100;
                }
                if (prev[j] != id) {
                    if (D_80179C48[id] < 0x80) {
                        D_80179C48[id] = 0x80;
                    }
                    if (D_80179D38[j] == D_800BCE48) {
                        if (j < mine) {
                            Ski_ShowMessage_80101A6C(0, D_801398B0, 0x100, 1);
                            Ski_PlaySE_8011F2E0(4);
                        }
                        if (mine < j) {
                            Ski_ShowMessage_80101A6C(0, D_801398BC, 0x100, 1);
                            Ski_PlaySE_8011F2E0(5);
                        }
                    }
                }
            }
        }
    }
    D_80142B18[D_800BCE0E] = D_800BCE4C;
    if (D_800BCEC0 & 4) {
        D_800BCEF0[D_800BCE0E] = 0x100;
        D_800BCEC0 &= ~4;
        if (!(D_80141E30[D_800BCE48].unk34 & 0x6000)) {
            if (++D_800BCE0E >= D_800BCE80) {
                D_800BCE0E = D_800BCE80 - 1;
                for (k = 0; k < D_800BCE80 - 1; k++) {
                    D_80142B18[k] = D_80142B18[k + 1];
                    D_800BCEF0[k] = D_800BCEF0[k + 1];
                }
                D_80142B18[k].b = 0;
                D_80142B18[k].a = 0;
                D_800BCEF0[k] = 0;
            }
            Ski_PlaySE_8011F2E0(6);
        }
        if (D_800BCEC0 & 0x80) {
            s16 v;
            Ski_PlaySE_8011F2E0(6);
            v = D_80141E30[D_800BCE48].unk50;
            if (D_8015DA08[0] == 0 && v >= 3 && v < 9) {
                Ski_ShowMessage_80101A6C(0, D_80140284, -0x3D80, 0);
            }
        }
    }
}
