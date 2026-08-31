#include "ctx.h"

typedef struct Struct8013DD74 {
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x7C - 0x28];
    s8 unk7C;
} Struct8013DD74;

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013DD74(Struct8013DD74 *arg0) {
    if (arg0->unk7C == -1) {
        arg0->unk7C = func_8008850C(0x705D, 0x1000, &arg0->unk24);
    }
}
