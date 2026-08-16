#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 pad[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;
extern void func_80140800(void);

void func_80054C3C(void) {
    if (D_800EC410.unk812C == 0x1D) {
        func_80140800();
    }
}
