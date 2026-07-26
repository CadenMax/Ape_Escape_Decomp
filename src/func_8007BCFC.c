#include "ctx.h"

typedef struct {
    char pad[0x815A];
    short unk815A;
} SomeStruct;

extern SomeStruct D_800EC410;

void func_8007BCFC(void) {
    D_800EC410.unk815A = 0;
}
