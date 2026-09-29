#include "ctx.h"

typedef struct UnkB4DC8 {
    u8 unk0[0x7B];
    u8 unk7B;
    u8 unk7C;
    u8 unk7D[0x5A];
    u8 unkD7;
    u8 unkD8;
    u8 unkD9;
    u8 unkDA[0xC];
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
} UnkB4DC8;

typedef struct UnkB4DCC {
    u8 unk0[0x88];
    s16 unk88[8][8][8];
} UnkB4DCC;

typedef struct UnkB4DC0 {
    u8 unk0[0x14];
    u8 unk14[4];
} UnkB4DC0;

extern u8 D_800AEC39;
extern u8 D_800A4A44[];
extern u8 D_800A4A68[];
extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DCC *D_800B4DCC;
extern UnkB4DC0 *D_800B4DC0;
extern s16 D_800B4DD8;

extern void func_800A3800();
extern void func_80040810(void);
extern u16 func_80032E50(void);

// Moves D_800B4DC8_curMonkey on along its patrol route: route length +0xD7,
// current step +0xD8, per-step waits +0xDA[], goal node +0xE6. With the debug
// flag D_800AEC39 it prints the developers' "goal: id=%d; gnode=%d, grp=%d ->"
// (monkey id +0x7C, goal node, step).
void Monkey_NextGoal_8003ADBC(void) {
    UnkB4DC8 *p;
    s32 rnd;
    s32 n;
    s32 rem;
    s32 i;
    s16 idx;
    s16 mask;
    s16 temp;

    if (D_800AEC39 != 0) {
        func_800A3800(D_800A4A44, D_800B4DC8_curMonkey->unk7C, D_800B4DC8_curMonkey->unkE6, D_800B4DC8_curMonkey->unkD8);
    }
    func_80040810();
    if (D_800B4DC8_curMonkey->unkD7 != 0) {
        if (D_800B4DC8_curMonkey->unkD9 < D_800B4DC8_curMonkey->unkDA[D_800B4DC8_curMonkey->unkD8]) {
            D_800B4DC8_curMonkey->unkD9 = D_800B4DC8_curMonkey->unkD9 + 1;
        } else {
            D_800B4DC8_curMonkey->unkD9 = 1;
            D_800B4DC8_curMonkey->unkD8 = (D_800B4DC8_curMonkey->unkD8 + 1) % D_800B4DC8_curMonkey->unkD7;
            D_800B4DC8_curMonkey->unkE8 = 0;
        }
        if (D_800B4DC8_curMonkey->unkDA[D_800B4DC8_curMonkey->unkD8] != 0) {
            rnd = func_80032E50();
            n = D_800B4DC8_curMonkey->unkDA[D_800B4DC8_curMonkey->unkD8];
            mask = D_800B4DC8_curMonkey->unkE8;
            rem = rnd % n;
            idx = rem;
            if ((mask >> rem) & 1) {
                for (i = 0; i < n; i++) {
                    if (((mask >> i) & 1) == 0) {
                        break;
                    }
                }
                idx = i;
                if (i == D_800B4DC8_curMonkey->unkDA[D_800B4DC8_curMonkey->unkD8]) {
                    idx = 0;
                }
            }
            p = D_800B4DC8_curMonkey;
            temp = D_800B4DCC->unk88[p->unk7C][p->unkD8][idx];
            p->unkE8 |= 1 << idx;
            p->unkE6 = temp;
        } else {
            D_800B4DC8_curMonkey->unkE6 = (s32)func_80032E50() % D_800B4DD8;
        }
    } else {
        D_800B4DC8_curMonkey->unkE6 = (s32)func_80032E50() % D_800B4DD8;
    }
    D_800B4DC0[D_800B4DC8_curMonkey->unkE6].unk14[D_800B4DC8_curMonkey->unk7B] = 1;
    D_800B4DC8_curMonkey->unkEE = 1;
    if (D_800AEC39 != 0) {
        func_800A3800(D_800A4A68, D_800B4DC8_curMonkey->unkE6, D_800B4DC8_curMonkey->unkD8);
    }
}
