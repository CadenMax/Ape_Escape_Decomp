#include "ctx.h"

typedef struct Unk8013EC44 {
    u8 unk00[0x81];
    u8 unk81;
} Unk8013EC44;

extern u32 D_800EC410;

void func_8013D73C(Unk8013EC44 *arg0);
void func_8013D8A8(Unk8013EC44 *arg0);
void func_8013D840(Unk8013EC44 *arg0);

void func_8013EC44(Unk8013EC44 *arg0) {
    u8 temp;

    if (D_800EC410 & 1) {
        temp = arg0->unk81;
        if (temp < 5) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D8A8(arg0);
            func_8013D8A8(arg0);
            func_8013D840(arg0);
        } else if (temp < 0xA) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D840(arg0);
        } else if (temp < 0xF) {
            func_8013D73C(arg0);
        }
    }
}
