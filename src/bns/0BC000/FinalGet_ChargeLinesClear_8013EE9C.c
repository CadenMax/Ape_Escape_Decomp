#include "ctx.h"

typedef struct Unk801427C0 {
    u8 unk0[6];
    u8 unk6;
    u8 unk7[5];
} Unk801427C0;

extern Unk801427C0 D_801427C0_chargeLines[32];

void FinalGet_ChargeLinesClear_8013EE9C(void) {
    s32 i;
    Unk801427C0 *p;

    i = 0x1F;
    p = D_801427C0_chargeLines;
    do {
        p->unk6 = 0;
        i--;
        p++;
    } while (i >= 0);
}
