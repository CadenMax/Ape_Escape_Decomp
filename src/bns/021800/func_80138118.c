#include "ctx.h"

typedef struct {
    u8 unk00[0x34];
    u16 unk34;
} Struct80154000;

extern u32 *D_8013BA08;

void func_80138118(void) {
    Struct80154000 *p = (Struct80154000 *)0x80154000;
    D_8013BA08 = (u32 *)((u32)p + (p->unk34 << 2));
}
