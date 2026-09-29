#include "ctx.h"

typedef struct Room {
    u8 pad0[0x14];
    u8 unk14[4];
} Room;

typedef struct Monkey {
    u8 pad0[0x24];
    VECTOR unk24;
    u8 pad34[0x7A - 0x34];
    u8 unk7A;
    u8 unk7B;
    u8 unk7C;
    u8 pad7D[0xD8 - 0x7D];
    u8 unkD8;
    u8 padD9[0xE6 - 0xD9];
    s16 unkE6;
    u8 padE8[0xEE - 0xE8];
    s16 unkEE;
    u8 padF0[0x210 - 0xF0];
    s32 unk210;
    u8 pad214[0x250 - 0x214];
} Monkey;

extern s16 D_800AEC48;
extern s16 D_800AEC46_aliveMonkeys;
extern Monkey *D_800B4DC8_curMonkey;
extern Room *D_800B4DC0;
extern Monkey *D_800E55B0_nearMonkeys[4];
extern Monkey D_800E55C0_monkeys[];
extern VECTOR D_800EC2C4;

extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern void func_80033088(void);
extern void func_8003A434(s32, s32, s32);
extern void Monkey_NextGoal_8003ADBC(void);
extern void func_80040810(void);

// Measures each uncaught monkey's distance to Spike (+0x210, via
// Vec_Distance_800346A4(&monkey->pos, &player pos)) and keeps the nearest ones (up to
// D_800AEC46_aliveMonkeys, at most 4) in D_800E55B0_nearMonkeys; a monkey pushed out of the
// set drops to state 1. The near set then gets its full per-frame update
// (Monkeys_UpdateNear_80042B88).
void Monkeys_SelectNearest_800426E4(void) {
    s16 sv[4];
    Monkey *save;
    Monkey *m;
    Monkey *mk;
    s16 i;
    s16 n;
    s16 best;
    s32 bestd;
    s32 found;
    s32 e6;
    s32 k;
    s32 d8;

    save = D_800B4DC8_curMonkey;
    if (D_800AEC48 == 0 || D_800AEC46_aliveMonkeys == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        sv[i] = D_800E55B0_nearMonkeys[i]->unk7C;
    }
    for (n = 0; n < D_800AEC48; n++) {
        mk = &D_800E55C0_monkeys[n];
        if ((u8)(mk->unk7A - 2) < 2) {
            continue;
        }
        D_800B4DC8_curMonkey = mk;
        D_800B4DC8_curMonkey->unk210 = Vec_Distance_800346A4(&mk->unk24, &D_800EC2C4);
        if (D_800B4DC8_curMonkey->unk7A == 4) {
            D_800B4DC8_curMonkey->unk7A = 1;
            func_80033088();
        }
    }
    for (i = 0; i < 4; i++) {
        D_800E55B0_nearMonkeys[i] = 0;
    }
    for (n = 0; n < D_800AEC48; n++) {
        bestd = -1000;
        best = -1;
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[n];
        found = 0;
        if ((u8)(D_800B4DC8_curMonkey->unk7A - 2) < 2) {
            continue;
        }
        for (i = 0; i < D_800AEC46_aliveMonkeys; i++) {
            if (D_800E55B0_nearMonkeys[i] == 0) {
                D_800E55B0_nearMonkeys[i] = D_800B4DC8_curMonkey;
                found = 1;
                break;
            }
            if (bestd < D_800E55B0_nearMonkeys[i]->unk210) {
                bestd = D_800E55B0_nearMonkeys[i]->unk210;
                best = i;
            }
        }
        if (!found && D_800B4DC8_curMonkey->unk210 < bestd) {
            if (D_800E55B0_nearMonkeys[best]->unk7A != 0) {
                D_800E55B0_nearMonkeys[best]->unk7A = 1;
            }
            D_800E55B0_nearMonkeys[best] = D_800B4DC8_curMonkey;
        }
    }
    for (i = 0; i < D_800AEC46_aliveMonkeys; i++) {
        D_800B4DC8_curMonkey = D_800E55B0_nearMonkeys[i];
        if (D_800B4DC8_curMonkey != 0) {
            k = D_800B4DC8_curMonkey->unk7A;
            func_8003A434(D_800B4DC8_curMonkey->unk7C, 4, i);
            if (k == 0) {
                Monkey_NextGoal_8003ADBC();
            }
        }
    }
    for (i = 0; i < D_800AEC46_aliveMonkeys; i++) {
        m = D_800E55B0_nearMonkeys[i];
        if (m != 0 && sv[i] != m->unk7C) {
            e6 = m->unkE6;
            D_800B4DC8_curMonkey = m;
            d8 = m->unkD8;
            if (e6 == -1) {
                Monkey_NextGoal_8003ADBC();
            } else {
                func_80040810();
                D_800B4DC8_curMonkey->unkE6 = e6;
                D_800B4DC8_curMonkey->unkD8 = d8;
            }
            D_800B4DC0[D_800B4DC8_curMonkey->unkE6].unk14[D_800B4DC8_curMonkey->unk7B] = 1;
            D_800B4DC8_curMonkey->unkEE = 1;
        }
    }
    D_800B4DC8_curMonkey = save;
}
