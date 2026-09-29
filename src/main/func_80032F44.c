#include "ctx.h"

typedef struct Struct800B4DC0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct800B4DC0;

typedef struct Struct800B4DC8 {
    u8 pad0[0xD4];
    s8 unkD4;
    u8 padD5[0xF2 - 0xD5];
    u16 unkF2;
} Struct800B4DC8;

extern Struct800B4DC0 *D_800B4DC0;
extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern u16 func_80032E50(void);

s32 func_80032F44(void) {
    if (D_800B4DC8_curMonkey->unkD4 > 0) {
        D_800B4DC8_curMonkey->unkD4--;
    }
    if ((D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk0 & 0x100000) || (D_800B4DC8_curMonkey->unkD4 > 0)) {
        return 1;
    }
    if ((u16)(func_80032E50() % 100) < 3) {
        D_800B4DC8_curMonkey->unkD4 = 4;
        return 1;
    }
    return 0;
}
