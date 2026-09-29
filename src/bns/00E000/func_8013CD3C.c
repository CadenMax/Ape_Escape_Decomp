#include "ctx.h"

typedef struct {
    u8 pad[0x110];
    s32 unk110[7];
} Unk394C;

typedef struct {
    u8 pad[0x8144];
    u16 unk8144;
    u8 pad8146[0x815C - 0x8146];
    u16 unk815C;
    u16 unk815E;
} Main;

typedef struct {
    u8 pad[0xA1];
    u8 unkA1;
    u8 unkA2;
} Unk51E0;

extern s16 D_8013AF7E;
extern s32 D_8013F2C8;
extern s32 D_800E1A50[];
extern Unk394C *D_800E394C;
extern s32 D_8013F2B8;
extern s16 D_8013F620;
extern s16 D_8013F614[];
extern s16 D_8013F62C[];
extern s16 D_8013F644[];
extern s32 D_8013F2C4;
extern s32 D_8013F2C0;
extern s16 D_8013AF82;
extern s16 D_8013F2BC;
extern s16 D_800E3944;
extern Main D_800EC410;
extern Unk51E0 D_800F51E0_gadgets;

extern s32 func_8002E540(s32);

s32 func_8013CD3C(s32 arg0, s32 arg1) {
    s32 i;
    s32 *p;
    s32 *q;
    Unk394C *u;

    D_8013AF7E = arg0;
    switch (arg0) {
    case 21:
        D_8013F2C8 = func_8002E540(-1);
        break;
    case 32:
        q = D_800E1A50;
        u = D_800E394C;
        p = u->unk110;
        if (D_8013F2B8 == 0) {
            D_8013F620 = 0;
            for (i = 0; i < 6; i++) {
                p[i] = q[i];
            }
            p[6] = D_8013F614[0];
            break;
        }
        for (i = 0; i < 12; i++) {
            D_8013F644[i] = D_8013F614[i];
        }
        if (D_8013F614[1] + D_8013F614[7] > 100) {
            D_8013F62C[1] = 100 - D_8013F614[1];
        } else {
            D_8013F62C[1] = D_8013F614[7];
        }
        D_8013F62C[7] = D_8013F62C[1];
        for (i = 2; i < 4; i++) {
            if (D_8013F614[i] + D_8013F614[i + 6] >= 100) {
                D_8013F62C[i] = 99 - D_8013F614[i];
                if (i != 1) {
                    D_8013F62C[i + 6] = D_8013F644[i + 6];
                } else {
                    D_8013F62C[7] = D_8013F62C[1];
                }
            } else {
                D_8013F62C[i + 6] = D_8013F62C[i] = D_8013F614[i + 6];
            }
        }
        for (i = 4; i < 6; i++) {
            if (D_8013F614[i] + D_8013F614[i + 6] > D_8013F614[i - 2] + D_8013F62C[i - 2]) {
                D_8013F62C[i] = (D_8013F614[i - 2] + D_8013F62C[i - 2]) - D_8013F614[i];
            } else if (D_8013F614[i] + D_8013F614[i + 6] >= 100) {
                D_8013F62C[i] = 99 - D_8013F614[i];
            } else {
                D_8013F62C[i] = D_8013F614[i + 6];
            }
            D_8013F62C[i + 6] = D_8013F62C[i];
        }
        p[0] = D_8013F644[7] - D_8013F62C[7];
        p[1] = D_8013F644[11] - D_8013F62C[11];
        p[2] = D_8013F644[10] - D_8013F62C[10];
        p[3] = D_8013F644[9] - D_8013F62C[9];
        p[4] = D_8013F644[8] - D_8013F62C[8];
        p[5] = q[5];
        p[6] = q[6];
        break;
    case 29:
if (arg1 == 0) { q = D_800E1A50; D_8013F614[6] = q[6]; D_8013F614[7] = q[0]; D_8013F614[8] = q[4]; D_8013F614[9] = q[3]; D_8013F614[10] = q[2]; D_8013F614[11] = q[1]; D_8013F2B8 = 0; } break;
    case 34:
        D_8013F2C4 = 0;
        if (D_8013F2B8 != 0) {
            D_800EC410.unk8144 += D_8013F62C[1];
            D_800EC410.unk815C += D_8013F62C[2];
            D_800EC410.unk815E += D_8013F62C[3];
            D_800F51E0_gadgets.unkA1 += D_8013F62C[4];
            D_800F51E0_gadgets.unkA2 += D_8013F62C[5];
        }
        u = D_800E394C;
        p = u->unk110;
        do {
        for (i = 0; i < 7; i++) {
            D_800E1A50[i] = p[i];
        }
        } while (0);
        break;
    case 24:
    case 31:
    case 40:
        D_8013AF82 = 1;
        break;
    case 26:
    case 37:
    case 39:
        D_8013F2C0 = 0;
        D_8013AF82 = 1;
        break;
    case 25:
        D_8013F2BC = 0;
        break;
    case 18:
    case 30:
    case 36:
    case 38:
        D_800E3944 = 0xB;
        break;
    case 14: case 15: case 16: case 17: case 19: case 20: case 22: case 23:
    case 27: case 28: case 33: case 35: case 41: case 42: case 43: case 44:
    case 45: case 46: case 47: case 48: case 49:
        break;
    }
    return 0;
}
