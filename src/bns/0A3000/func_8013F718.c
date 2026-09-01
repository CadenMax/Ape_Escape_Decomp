#include "ctx.h"

typedef struct Unk8013EC44 {
    u8 unk00[0x80];
    u8 unk80;
    u8 unk81;
} Unk8013EC44;

extern u32 D_800EC410;
extern void func_8013D73C(Unk8013EC44 *arg0);
extern void func_8013D8A8(Unk8013EC44 *arg0);
extern void func_8013D840(Unk8013EC44 *arg0);

void func_8013F718(Unk8013EC44 *arg0) {
    u8 temp;

    if ((arg0->unk80 != 0xD) && (D_800EC410 & 1)) {
        temp = arg0->unk81;
        if (temp < 5U) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D8A8(arg0);
            func_8013D8A8(arg0);
            func_8013D840(arg0);
            func_8013D840(arg0);
            return;
        }
        if (temp < 0xAU) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D8A8(arg0);
            func_8013D840(arg0);
            return;
        }
        if (temp < 0xFU) {
            func_8013D73C(arg0);
            func_8013D840(arg0);
            return;
        }
        if (temp < 0x14U) {
            func_8013D73C(arg0);
        }
    }
}
