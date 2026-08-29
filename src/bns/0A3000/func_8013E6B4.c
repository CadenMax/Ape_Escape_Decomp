#include "ctx.h"

typedef struct Unk8013E6B4 {
    char unk00[0x7C];
    s8 unk7C;
} Unk8013E6B4;

extern void func_800881F8(s32);

void func_8013E6B4(Unk8013E6B4 *arg0) {
    s8 temp;

    temp = arg0->unk7C;
    if (temp != -1) {
        func_800881F8(temp);
    }
    arg0->unk7C = -1;
}
