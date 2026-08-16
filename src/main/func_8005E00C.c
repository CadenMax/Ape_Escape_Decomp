#include "ctx.h"

typedef struct {
    char pad[0x8104];
    s32 unk8104;
} SomeBigStruct;

extern SomeBigStruct D_800EC410;

s32 func_8005E00C(void) {
    return D_800EC410.unk8104;
}
