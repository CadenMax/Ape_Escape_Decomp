#include "ctx.h"

typedef struct Unk8013E26C {
    u8 unk00[0x7C];
    s8 unk7C;
} Unk8013E26C;

extern void func_800881F8(s32);

void func_8013E26C(Unk8013E26C *arg0) {
    s8 temp;

    temp = arg0->unk7C;
    if (temp != -1) {
        func_800881F8(temp);
    }
    arg0->unk7C = -1;
}
