#include "ctx.h"

typedef struct Struct8013E57C {
    char unk00[0x24];
    u8 unk24[0x58];
    s8 unk7C;
} Struct8013E57C;

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013E57C(Struct8013E57C *arg0) {
    if (arg0->unk7C == -1) {
        arg0->unk7C = func_8008850C(0x70B0, 0x1000, &arg0->unk24);
    }
}
