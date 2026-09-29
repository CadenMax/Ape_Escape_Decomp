#include "ctx.h"

typedef struct {
    s32 unk0;
    s8 pad4[0xC];
    s16 unk10;
    s8 pad12[6];
} Unk4DC0;

typedef struct {
    s8 pad0[0x20C];
    s32 unk20C;
    s8 pad210[0x1C];
    u16 unk22C;
} Unk4DC8;

extern Unk4DC0 *D_800B4DC0;
extern Unk4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80033A0C(void);
extern s32 func_80052C6C(s16);

s32 func_80034A4C(s16 arg0) {
    s32 ret;

    ret = 0;
    if (((D_800B4DC0[arg0].unk0 & 4) && D_800B4DC8_curMonkey->unk22C == 0) ||
        ((D_800B4DC0[arg0].unk0 & 8) && func_80033A0C() == 0 &&
         D_800B4DC8_curMonkey->unk20C < D_800B4DC0[arg0].unk10) ||
        ((D_800B4DC0[arg0].unk0 & 0x8000) && D_800B4DC8_curMonkey->unk20C >= 0x5DD) ||
        ((D_800B4DC0[arg0].unk0 & 0x10000) &&
         func_80052C6C(D_800B4DC0[arg0].unk10) == 2)) {
        ret = 1;
    }
    return ret;
}
