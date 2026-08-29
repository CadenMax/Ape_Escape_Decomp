#include "ctx.h"

typedef struct Unk8013EC60 {
    char unk00[0x24];
    u8 unk24[0x58];
    s8 unk7C;
} Unk8013EC60;

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013EC60(Unk8013EC60 *arg0) {
    if (arg0->unk7C == -1) {
        arg0->unk7C = func_8008850C(0x705D, 0x1000, arg0->unk24);
    }
}
