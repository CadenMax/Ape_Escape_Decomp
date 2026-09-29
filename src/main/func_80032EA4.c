#include "ctx.h"

typedef struct Struct4DB0 {
    u8 pad0[0x4];
    s16 unk4;
    u8 pad6[0x82];
} Struct4DB0;

typedef struct Struct4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[3];
    u8 unk7C;
    u8 pad7D[0x242 - 0x7D];
    s16 unk242;
} Struct4DC8;

typedef struct StructAEA20 {
    s32 unk0;
    s32 unk4;
} StructAEA20;

extern Struct4DC8 *D_800B4DC8_curMonkey;
extern Struct4DB0 *D_800B4DB0;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];

s32 func_80032EA4(void) {
    Struct4DC8 *p;

    p = D_800B4DC8_curMonkey;
    if (((p->unk78 == 3) || (p->unk78 == 8)) && (D_800B4DB0[p->unk7C].unk4 == 0)) {
        return 0;
    }
    p = D_800B4DC8_curMonkey;
    if ((p->unk78 >= 0x32) && (p->unk78 <= 0x34)) {
        return p->unk242;
    }
    return D_800AEA20_monkeyActionInfo[p->unk78].unk0;
}
