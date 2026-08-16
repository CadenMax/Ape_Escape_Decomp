#include "ctx.h"

typedef struct {
    char pad[0x812E];
    u16 unk812E;
} SomeStruct;

extern SomeStruct D_800EC410;

s32 func_8005AB8C(void) {
    return D_800EC410.unk812E == 0x53;
}
