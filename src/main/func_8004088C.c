#include "ctx.h"

typedef struct Room {
    u8 pad0[0xA];
    u8 unkA;
    u8 padB;
    u16 *unkC;
    u8 pad10[4];
    u8 unk14[4];
} Room;

typedef struct Player {
    u8 pad0[0x7B];
    u8 unk7B;
    u8 pad7C[0xEA - 0x7C];
    u16 unkEA;
    s16 unkEC;
    s16 unkEE;
    u8 padF0[2];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x248 - 0xF6];
    u32 unk248;
} Player;

extern s16 D_800B4DD8;
extern Room *D_800B4DC0;
extern Player *D_800B4DC8_curMonkey;

extern s32 func_80037EAC(s32, s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void func_8004088C(void) {
    Player *p;
    u8 *e;
    s32 flag;
    s32 i;
    s32 j;
    s32 cnt;
    u16 d;
    s32 k;
    s32 v;
    s16 m;

    flag = 0;
    p = D_800B4DC8_curMonkey;
    if ((p->unk248 >> 27) & 1) {
        if (D_800B4DC0[p->unkF2].unk14[p->unk7B] != 0) {
            return;
        }
        if (D_800B4DC0[p->unkF4].unk14[p->unk7B] != 0) {
            return;
        }
        p->unk248 &= 0xF7FFFFFF;
        flag = 1;
    }
    D_800B4DC8_curMonkey->unkEA++;
    D_800B4DC8_curMonkey->unk248 &= 0xF7FFFFFF;
    if (D_800B4DC8_curMonkey->unkEA % 2 == 1 && flag == 0) {
        for (i = 0; i < D_800B4DD8; i++) {
            if (D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B] != 0) {
                D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B] = MAX(MIN(D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B] + 1, 0xFF), 1);
            }
        }
        return;
    }
    D_800B4DC8_curMonkey->unk248 &= 0xF7FFFFFF;
    cnt = 0;
    for (i = 0; i < D_800B4DD8; i++) {
        if (D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B] == 0) {
            for (j = 0; j < D_800B4DC0[i].unkA; j++) {
                d = D_800B4DC0[i].unkC[j];
                k = d & 0x3FFF;
                if (D_800B4DC0[k].unk14[D_800B4DC8_curMonkey->unk7B] >= 2 && (d & 0x4000) && func_80037EAC(i, k)) {
                    cnt++;
                    D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B] = 1;
                }
            }
        }
    }
    D_800B4DC8_curMonkey->unkEE = cnt;
    if (cnt == 0) {
        m = 0;
        D_800B4DC8_curMonkey->unk248 |= 0x08000000;
        for (i = 0; i < D_800B4DD8; i++) {
            v = D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B];
            if (v < m) {
                v = m;
            }
            m = v;
        }
    }
}
