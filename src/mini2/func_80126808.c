#include "ctx.h"

typedef struct Elem {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0xC];
} Elem;

typedef struct Struct80126808 {
    u8 unk0[0x10];
    Elem *unk10;
    u8 unk14[0x22];
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 unk39;
    u8 unk3A[10][0x10];
    u8 unkDA[0x46];
} Struct80126808;

extern Struct80126808 D_8016F3F8[];
extern Elem *D_80170F48;
extern Elem *D_80170F4C;

extern u8 func_801267AC(u8, u8, u8, u8);
extern void func_801280E0(u8, u8);
extern void func_80126CB0(s16, u8, u8);
extern void func_80128820(u8, s32);

void func_80126808(u8 arg0) {
    Struct80126808 *p;
    u8 i;
    u8 j;
    u8 count;

    p = D_8016F3F8;
    p = &p[arg0];
    count = 0;
    if (p->unk38 == 0) {
        return;
    }

    if (p->unk3A[5][0] != 0) {
        D_80170F48 = p->unk10;
        if (D_80170F48->unk0 != p->unk3A[6][0]) {
            if (p->unk3A[7][0] != 0) {
                D_80170F48->unk0 = func_801267AC(p->unk3A[6][0], p->unk3A[9][0], p->unk3A[8][0], p->unk3A[7][0]);
                p->unk3A[7][0]--;
            } else {
                D_80170F48->unk0 = p->unk3A[6][0];
            }
            func_801280E0(arg0, D_80170F48->unk0);
            count++;
        }
    }

    D_80170F4C = p->unk10 + 1;
    for (i = 0; i < 0x10; i++) {
        if (D_80170F4C->unk3 != p->unk3A[1][i] && p->unk3A[0][i] == 1) {
            if (p->unk3A[2][i] != 0) {
                D_80170F4C->unk3 = func_801267AC(p->unk3A[1][i], p->unk3A[4][i], p->unk3A[3][i], p->unk3A[2][i]);
                p->unk3A[2][i]--;
            } else {
                D_80170F4C->unk3 = p->unk3A[1][i];
            }
            func_80126CB0(arg0, i, D_80170F4C->unk3);
            count++;
        }
        D_80170F4C++;
    }

    if (count == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 0x10; j++) {
                p->unk3A[i][j] = 0;
            }
        }
        if (p->unk36 != 0) {
            p->unk36 = 0;
            func_80128820(arg0, 1);
        }
        p->unk38 = 0;
    }
}
