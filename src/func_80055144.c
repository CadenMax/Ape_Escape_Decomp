#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_801412FC(void);
extern void func_80055348(void);

void func_80055144(void) {
    if (D_800EC410.unk812C == 0x16) {
        func_801412FC();
    } else {
        func_80055348();
    }
}
