#include "ctx.h"

typedef struct Thing {
    s8 unk00[0x1A];
    s16 unk1A;
} Thing;

extern Thing *D_800EC410[];

s32 func_8013D174(void) {
    return D_800EC410[0x208A]->unk1A >= 4;
}
