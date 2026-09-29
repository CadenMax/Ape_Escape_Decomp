#include "ctx.h"

typedef struct Unk800B4DB0 {
    u16 unk0;
    u8 pad[0x86];
} Unk800B4DB0;

typedef struct Unk800B4DC8 {
    u8 pad[0x7C];
    u8 unk7C;
} Unk800B4DC8;

extern Unk800B4DB0 *D_800B4DB0;
extern Unk800B4DC8 *D_800B4DC8_curMonkey;

s32 func_80035770(void) {
    s32 temp;

    temp = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk0;
    if (temp == 0xC0) {
        goto ret55;
    }
    if (temp <= 0xC0) {
        if (temp == 0x40) {
            goto ret55;
        }
        if (temp > 0x40) {
            goto ret56;
        }
        if (temp == 0) {
            goto ret57;
        }
        goto ret56;
    }
    if (temp == 0x140) {
        goto ret57;
    }
    goto ret56;
ret55:
    return 0x55;
ret56:
    return 0x56;
ret57:
    return 0x57;
}
