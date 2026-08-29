#include "ctx.h"

typedef struct Unk80140EDC {
    u8 unk00[0x7C];
    s8 unk7C;
} Unk80140EDC;

extern void func_800881F8(s32);

void func_80140EDC(Unk80140EDC *arg0) {
    s8 temp;

    temp = arg0->unk7C;
    if (temp != -1) {
        func_800881F8(temp);
    }
    arg0->unk7C = -1;
}
