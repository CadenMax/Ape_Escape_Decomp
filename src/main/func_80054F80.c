#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern void func_801402E8(void);

void func_80054F80(void) {
    if ((D_800EC410.unk812C == 4) || (D_800EC410.unk812C == 0x21)) {
        func_801402E8();
    }
}
