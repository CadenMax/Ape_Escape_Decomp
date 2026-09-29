#include "ctx.h"

typedef struct Struct4DB0 {
    u8 pad0[0xC];
    s16 unkC[7];
    s16 unk1A;
    u8 pad1C[0x88 - 0x1C];
} Struct4DB0;

typedef struct Struct4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[3];
    u8 unk7C;
    u8 pad7D[0x20C - 0x7D];
    s32 unk20C;
    u8 pad210[0xC];
    s32 unk21C;
    u8 pad220[0x248 - 0x220];
    u32 pad248_0 : 28;
    u32 b28 : 1;
    u32 b29 : 1;
    u32 pad248_30 : 2;
} Struct4DC8;

typedef struct {
    u8 pad0[0x70];
    s32 unk70;
} Struct4DB8;

extern Struct4DC8 *D_800B4DC8_curMonkey;
extern Struct4DB0 *D_800B4DB0;
extern Struct4DB8 *D_800B4DB8;
extern u8 D_800B4DC4;

extern s32 func_80033A0C(void);
extern s32 func_80040214(s32);

s32 func_800405E4(u32 arg0) {
    s32 k;
    s32 x;
    s32 flag;
    s32 ok;

    if (func_80033A0C() != 0) {
        return D_800B4DC8_curMonkey->b28 = 1;
    }
    k = 1;
    if (D_800B4DC4 == 0) {
        k = D_800B4DB8->unk70 & 0xF;
    }
    if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unkC[k] > D_800B4DC8_curMonkey->unk20C || D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk1A > D_800B4DC8_curMonkey->unk20C) {
        if (D_800B4DC8_curMonkey->unk78 == 3 || D_800B4DC8_curMonkey->unk78 == 8) {
            return D_800B4DC8_curMonkey->b28 = D_800B4DC8_curMonkey->b29 = 1;
        }
        if (k == 7) {
            return D_800B4DC8_curMonkey->b28 = 1;
        }
        x = D_800B4DC8_curMonkey->unk21C;
        flag = 0;
        switch (arg0) {
        case 0:
        default:
            flag = 1;
            ok = 1;
            break;
        case 1:
            flag = 1;
            ok = (x >= 0 && x < 0x239) || (x >= 0xDC8 && x < 0x1001);
            break;
        case 2:
            ok = x >= 0x1C8 && x < 0x639;
            break;
        case 3:
            ok = x >= 0x5C8 && x < 0xA39;
            break;
        case 4:
            ok = x >= 0x9C8 && x < 0xE39;
            break;
        }
        if (ok) {
            return D_800B4DC8_curMonkey->b28 = D_800B4DC8_curMonkey->b29 = func_80040214(flag);
        }
        D_800B4DC8_curMonkey->b29 = 0;
        D_800B4DC8_curMonkey->b28 = 0;
        return 0;
    }
    D_800B4DC8_curMonkey->b29 = 0;
    D_800B4DC8_curMonkey->b28 = 0;
    return 0;
}
