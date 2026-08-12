#include "ctx.h"

typedef struct {
    u8 unk00[0x10];
    u8 *unk10;
    u8 unk14[0x22];
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 unk39;
    u8 unk3A[10][16];
    u8 unkDA[0x46];
} Struct800F5B80;

extern Struct800F5B80 D_800F5B80[];
extern u8 *D_800B4EA0;
extern u8 *D_800B4EA4;

extern u8 func_800A0BEC(u8, u8, u8, u8);
extern void func_800A10F8(s16, u8, u8);
extern void func_800A2508(s16, s16);
extern void func_800A2C4C(s16, s16);

void func_800A0C44(u8 arg0) {
    Struct800F5B80 *p;
    s16 count;
    u8 i;
    u8 j;

    p = D_800F5B80;
    p += arg0;
    count = 0;
    if (p->unk38 != 0) {
        if (p->unk3A[5][0] != 0) {
            D_800B4EA4 = p->unk10;
            if (*D_800B4EA4 != p->unk3A[6][0]) {
                if (p->unk3A[7][0] != 0) {
                    *D_800B4EA4 = func_800A0BEC(p->unk3A[6][0], p->unk3A[9][0], p->unk3A[8][0], p->unk3A[7][0]);
                    p->unk3A[7][0]--;
                } else {
                    *D_800B4EA4 = p->unk3A[6][0];
                }
                func_800A2508(arg0, *D_800B4EA4);
                count++;
            }
        }
        D_800B4EA0 = p->unk10 + 0x10;
        for (i = 0; i < 16; i++) {
            if (D_800B4EA0[3] != p->unk3A[1][i] && p->unk3A[0][i] == 1) {
                if (p->unk3A[2][i] != 0) {
                    D_800B4EA0[3] = func_800A0BEC(p->unk3A[1][i], p->unk3A[4][i], p->unk3A[3][i], p->unk3A[2][i]);
                    p->unk3A[2][i]--;
                } else {
                    D_800B4EA0[3] = p->unk3A[1][i];
                }
                func_800A10F8(arg0, i, D_800B4EA0[3]);
                count++;
            }
            D_800B4EA0 += 0x10;
        }
        if (count == 0) {
            for (i = 0; i < 10; i++) {
                for (j = 0; j < 16; j++) {
                    p->unk3A[i][j] = 0;
                }
            }
            if (p->unk36 != 0) {
                p->unk36 = 0;
                func_800A2C4C(arg0, 1);
            }
            p->unk38 = 0;
        }
    }
}
