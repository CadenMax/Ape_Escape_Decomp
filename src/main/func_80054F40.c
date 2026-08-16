#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;
extern void func_8013F71C(void);

void func_80054F40(void) {
    if (D_800EC410.unk812C == 4) {
        func_8013F71C();
    }
}
