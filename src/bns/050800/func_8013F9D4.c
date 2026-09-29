#include "ctx.h"

typedef struct Unk8013F9D4 {
    u8 unk00[0x80];
    s8 unk80;
} Unk8013F9D4;

extern u16 D_800AE9D0;
extern void Obj_Countdown_800558AC(Unk8013F9D4 *arg0, s32 arg1);

void func_8013F9D4(Unk8013F9D4 *arg0) {
    u16 temp;

    arg0->unk80 = 1;
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    Obj_Countdown_800558AC(arg0, (temp >> 9) + 0x40);
}
