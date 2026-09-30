#include "ctx.h"

typedef struct {
    u16 id;
    u16 win;
    u16 lose;
    u16 unk6;
} Rec;

typedef struct {
    u8 pad0[0x3A2];
    s16 unk3A2;
    u8 pad3A4[0x826];
    u16 unkBCA;
} Obj;

extern s16 D_800BCF1C;
extern s16 D_800BCF1E;
extern s16 D_800BCF44;
extern s16 D_800BCF2E;
extern s16 D_800BCF42;
extern s16 D_800BCF26;
extern s16 D_800BCE84;
extern s16 D_800BCE14;
extern u16 D_800BCF1A;
extern u16 D_800BCF18;
extern u32 D_800BCE00;
extern Obj D_80146380;
extern Rec D_80147770[];
extern u16 D_8012EDF8[];
extern s16 D_80135E78[];
extern s16 D_80135E50[];

extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s32, s32, s32);
extern void Boxing_BuildLadder_80117648(s32);
extern void Boxing_LadderScreen_8010EFBC(s32);
extern s16 Boxing_RunGame_80116FCC(s32);
extern void func_801209D8(s32);
extern void Boxing_ClearScreen_801119F4(void);
extern void Boxing_ChampionEnding_801164FC(s32);

s16 Boxing_Championship_801179EC(void) {
    Rec *rec;
    Rec tmp;
    s16 r;
    s16 n;
    s16 j;
    u16 id;
    s16 t;

    D_800BCF1C = D_800BCF1E = -1;
    Boxing_LoadHeads_80110464();
    t = Boxing_SelectBoxer_8010CE00(D_800BCF44, 0, 7);
    if (t >= 0) {
        D_800BCF44 = t;
    }
    D_80146380.unk3A2 = D_800BCF44;
    Boxing_BuildLadder_80117648(D_800BCF44);
    D_800BCF2E = 0;
    D_800BCF42 = 5;
    Boxing_LadderScreen_8010EFBC(5);
    for (;;) {
        n = D_800BCF42;
        { s32 m = n - 1; rec = &D_80147770[m]; }
        D_80146380.unkBCA = rec->id;
        if (n >= 2) {
            D_800BCF26 = D_8012EDF8[(s16)rec->id];
        } else {
            D_800BCF26 = 7;
        }
        r = Boxing_RunGame_80116FCC(0);
        if (r != 0) {
            break;
        }
        n = D_800BCF42;
        D_80147770[n].unk6 = D_800BCF2E;
        switch (D_800BCE84) {
        case 0:
            D_80147770[n].win++;
            D_80147770[n - 1].lose++;
            break;
        case 1:
            D_80147770[n].lose++;
            D_80147770[n - 1].win++;
            break;
        }
        if (D_800BCE84 != 0) {
            break;
        }
        r = D_80146380.unkBCA;
        if ((u16)r < 0x14) {
            for (j = 0; j < D_800BCE14; j++) {
                if (D_80135E78[j] == r) {
                    break;
                }
            }

            if (j == D_800BCE14) {
                { s16 *tb = D_80135E78; tb[j] = r; }
                D_80135E50[j] = 0x400;
                D_800BCE14++;
            }
            t = D_800BCF18 + (D_800BCF1A << 8);
            if (t < D_80135E50[j]) {
                D_80135E50[j] = t;
            }
        }
        tmp = D_80147770[D_800BCF42 - 1];
        D_80147770[D_800BCF42 - 1] = D_80147770[D_800BCF42];
        D_80147770[D_800BCF42] = tmp;
        if (--D_800BCF42 == 0) {
            D_800BCE00 |= 0x40000;
            func_801209D8(0);
            Boxing_ClearScreen_801119F4();
            func_801209D8(0x1E);
            Boxing_ChampionEnding_801164FC(D_800BCF2E);
            r = 0;
            break;
        }
        Boxing_LadderScreen_8010EFBC(D_800BCF42);
    }
    return r;
}
