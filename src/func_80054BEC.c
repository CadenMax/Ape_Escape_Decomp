#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013F4F4(void);
extern void func_80055348(void);

void func_80054BEC(void) {
    if (D_800EC410.unk812C == 0x14) {
        func_8013F4F4();
    } else {
        func_80055348();
    }
}
