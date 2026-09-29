#include "ctx.h"

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0xF2 - 0x79];
    u16 unkF2;
    u8 padF4[0x214 - 0xF4];
    s32 unk214;
    s32 unk218;
    u8 pad21C[4];
    s16 unk220;
    u8 pad222[6];
    s32 unk228;
} Monkey;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
} D_800EC410_t;

extern Monkey *D_800B4DC8_curMonkey;
extern D_800EC410_t D_800EC410;

s32 func_8003518C(void) {
    s16 x;
    s32 ret;

    if (D_800B4DC8_curMonkey->unk78 == 12 || D_800B4DC8_curMonkey->unk78 == 36) {
        x = D_800B4DC8_curMonkey->unk220 * 2;
    } else if (D_800B4DC8_curMonkey->unk78 == 9) {
        x = D_800B4DC8_curMonkey->unk220 * 15 / 10;
    } else if ((D_800EC410.unk812E == 0x4D && (D_800B4DC8_curMonkey->unkF2 == 5 || D_800B4DC8_curMonkey->unkF2 == 6 || D_800B4DC8_curMonkey->unkF2 == 0x13 || D_800B4DC8_curMonkey->unkF2 == 0x14 || D_800B4DC8_curMonkey->unkF2 == 0xB4 || D_800B4DC8_curMonkey->unkF2 == 0xB5 || D_800B4DC8_curMonkey->unkF2 == 0x9E || D_800B4DC8_curMonkey->unkF2 == 0x9F || D_800B4DC8_curMonkey->unkF2 == 0xA4))) {
        x = D_800B4DC8_curMonkey->unk220 / 2;
    } else if (D_800EC410.unk812E == 0x1A && ((D_800B4DC8_curMonkey->unkF2 == 0x97 || D_800B4DC8_curMonkey->unkF2 == 0x98 || D_800B4DC8_curMonkey->unkF2 == 0x99 || D_800B4DC8_curMonkey->unkF2 == 0x9C || D_800B4DC8_curMonkey->unkF2 == 0x9D || D_800B4DC8_curMonkey->unkF2 == 0x9E || D_800B4DC8_curMonkey->unkF2 == 0x9F || D_800B4DC8_curMonkey->unkF2 == 0xA0 || D_800B4DC8_curMonkey->unkF2 == 0xA9 || D_800B4DC8_curMonkey->unkF2 == 0xAA || D_800B4DC8_curMonkey->unkF2 == 0xAB || D_800B4DC8_curMonkey->unkF2 == 0xAD))) {
        x = D_800B4DC8_curMonkey->unk220 / 2;
    } else {
        x = D_800B4DC8_curMonkey->unk220;
    }
    ret = 0;
    if (D_800B4DC8_curMonkey->unk228 & 2) {
        if (D_800B4DC8_curMonkey->unk218 < x) {
            goto one;
        }
    } else if (D_800B4DC8_curMonkey->unk214 < x) {
one:
        ret = 1;
    }
    return ret;
}
