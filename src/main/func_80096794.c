#include "ctx.h"

typedef struct {
    u8 pad0[0x8128];
    u16 unk8128;
    u16 unk812A;
    u16 unk812C;
    u16 unk812E;
    u16 unk8130;
    u8 pad8132[2];
    u8 unk8134;
    u8 pad8135;
    u16 unk8136;
    u8 pad8138[0x8164 - 0x8138];
    u16 unk8164;
    u8 pad8166[2];
    u16 unk8168;
    u8 pad816A[0x816E - 0x816A];
    u16 unk816E;
    u8 pad8170[4];
    u8 unk8174[8];
    u8 pad817C[0x818E - 0x817C];
    u16 unk818E;
    u16 unk8190;
    u16 unk8192;
    u8 *unk8194;
} Big;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 pad[11];
} Entry;

extern Big D_800EC410;
extern u8 D_800DFFE0[12][0x18];
extern u8 D_800DFEC0[12][0x18];
extern u8 D_800DF8E0[][8];
extern s16 D_800B3978;
extern s32 D_801544CC;
extern u16 D_800E00A0[];
extern u8 D_800DFD48;
extern u8 D_800DFD70;
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58[];
extern u16 D_800E00D0;
extern u16 D_800B396C[];

extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Level_80010CC0(s32);
extern void func_8003319C(void);
extern void func_8005ADB0(void);
extern void func_80084894(void);
extern void func_800509C4(void);
extern void func_80086220(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern s32 func_800966CC(s32);

s32 func_80096794(s32 arg0) {
    s16 i;
    s16 j;
    s32 n;
    Entry *tbl;
    u8 *hdr;
    u8 *p;

    D_800EC410.unk812A = Room_Kind_80010CA4(arg0);
    D_800EC410.unk812C = Room_Level_80010CC0(arg0);
    if (D_800EC410.unk8134 == 1) {
        D_800EC410.unk816E = 0;
        if (D_800EC410.unk8128 == 0x13) {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0[i][j] = 0;
                }
            }
        }
    }
    D_800EC410.unk8168 = 0;
    D_800B3978 = 1;
    func_8003319C();
    func_8005ADB0();
    func_80084894();
    func_800509C4();
    func_80086220();
    n = Level_FirstRoom_8009772C(D_800EC410.unk812C);
    if (n == arg0 && D_800EC410.unk812C != 0x1F && D_800EC410.unk812C != 0x20 && D_800EC410.unk812C != 0x22 &&
        D_800EC410.unk812C != 0x21 && D_800EC410.unk812A != 3) {
        hdr = (u8 *)0x80154000 + *(s32 *)0x801544CC;
        tbl = (Entry *)0x80102400;
        p = hdr + 0x40;
        D_800EC410.unk8194 = hdr;
        D_800EC410.unk8130 = tbl[D_800EC410.unk812C].b0;
        if (D_800EC410.unk8128 == 0x13) {
            D_800EC410.unk8190 = tbl[D_800EC410.unk812C].b4;
        } else {
            D_800EC410.unk8190 = tbl[D_800EC410.unk812C].b2;
        }
        i = 0;
        D_800EC410.unk818E = func_800966CC(D_800EC410.unk812C);
        for (; i < D_800EC410.unk8130 * 2; i++) {
            D_800E00A0[i] = ((u16 *)(p + 6))[i];
        }
        if ((u16)(D_800EC410.unk812C - 0x18) < 6) {
            D_800EC410.unk8192 = 0;
            for (i = 0x18; i < 0x1E; i++) {
                D_800EC410.unk8192 += tbl[i].b3;
            }
        } else {
            D_800EC410.unk8192 = tbl[D_800EC410.unk812C].b3;
        }
        if (n != 0x45) {
            if (D_800EC410.unk8128 == 0x13) {
                for (i = 0; i < 12; i++) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[i][j] = 0;
                    }
                }
                if (D_800EC410.unk812C == 0x1C) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[0][j] = D_800DFFE0[0][j];
                    }
                } else if (D_800EC410.unk812C == 0x1B) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[0][j] = D_800DFFE0[1][j];
                        D_800DFEC0[1][j] = D_800DFFE0[2][j];
                        D_800DFEC0[2][j] = D_800DFFE0[3][j];
                        D_800DFEC0[3][j] = D_800DFFE0[4][j];
                        D_800DFEC0[4][j] = D_800DFFE0[5][j];
                    }
                }
            } else {
                for (i = 0; i < D_800EC410.unk8130; i++) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[i][j] = D_800DF8E0[Level_FirstRoom_8009772C(D_800EC410.unk812C) + i][j];
                    }
                }
            }
        } else {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DFEC0[i][j] = 0;
                }
            }
        }
        for (i = 0; i < 8; i++) {
            D_800EC410.unk8174[i] = D_800DFEC0[arg0 - Level_FirstRoom_8009772C(D_800EC410.unk812C)][i];
        }
        if (D_800EC410.unk8128 == 0x13) {
            D_800EC410.unk8136 = 2;
        } else if ((u16)(D_800EC410.unk812C - 0x18) < 6) {
            D_800EC410.unk8136 = D_800DFD48;
            D_800EC410.unk816E = D_800DFD70;
        } else {
            D_800EC410.unk8136 = D_800DFD30_levelStatus[D_800EC410.unk812C];
            D_800EC410.unk816E = D_800DFD58[D_800EC410.unk812C];
        }
        D_800E00D0 = D_800EC410.unk8136;
    } else if (D_800EC410.unk812C == 0x21) {
        D_800EC410.unk8130 = 1;
        D_800EC410.unk818E = D_800B396C[D_800EC410.unk8164];
        D_800EC410.unk8190 = D_800B396C[D_800EC410.unk8164];
        D_800EC410.unk8192 = 0;
    } else {
        D_800EC410.unk8130 = 0;
        D_800EC410.unk818E = 0;
        D_800EC410.unk8190 = 0;
        D_800EC410.unk8192 = 0;
    }
    return 0;
}
