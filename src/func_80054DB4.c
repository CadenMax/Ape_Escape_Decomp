#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;
extern void func_8013EA4C(void);

void func_80054DB4(void) {
    if (D_800EC410.unk812C == 0x11) {
        func_8013EA4C();
    }
}
