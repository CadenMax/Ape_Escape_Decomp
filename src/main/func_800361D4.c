#include "ctx.h"

typedef struct Unk800B4DB0 {
    s16 unk0[6];
    s16 unkC[8];
    s16 unk1C[54];
} Unk800B4DB0;

typedef struct Unk800B4DB8 {
    u8 pad0[0x70];
    u32 unk70;
} Unk800B4DB8;

typedef struct Unk800B4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[3];
    u8 unk7C;
    u8 pad7D[0x20C - 0x7D];
    s32 unk20C;
    u8 pad210[0x248 - 0x210];
    u32 unk248;
} Unk800B4DC8;

extern s32 func_80033A0C(void);
extern s32 func_80033B30(void);
extern Unk800B4DB0 *D_800B4DB0;
extern Unk800B4DB8 *D_800B4DB8;
extern Unk800B4DC8 *D_800B4DC8_curMonkey;

s32 func_800361D4(void) {
    s32 flag;

    if (func_80033A0C() != 0) {
        return 0;
    }
    if (func_80033B30() != 0) {
        if (((D_800B4DC8_curMonkey->unk248 >> 19) & 1) != 0) {
            return 0;
        }
    }
    flag = (D_800B4DB8->unk70 & 0xF) < 2U;
    if (flag != 0) {
        if (D_800B4DC8_curMonkey->unk20C < D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unkC[flag]) {
            return 1;
        }
    }
    if (D_800B4DC8_curMonkey->unk78 == 0x33) {
        if (D_800B4DC8_curMonkey->unk20C < D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unkC[7] * 3) {
            return 1;
        }
    }
    return D_800B4DC8_curMonkey->unk20C < D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unkC[7];
}
