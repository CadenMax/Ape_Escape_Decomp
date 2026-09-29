#include "ctx.h"

typedef struct Unk800B4DB0 {
    u16 unk0;
    u8 pad2[0x86];
} Unk800B4DB0;

typedef struct Unk800B4DC8 {
    u8 pad0[0x7C];
    u8 unk7C;
} Unk800B4DC8;

extern Unk800B4DB0 *D_800B4DB0;
extern Unk800B4DC8 *D_800B4DC8_curMonkey;

s32 func_800356E0(void) {
    s32 temp;

    temp = D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk0;
    if (temp == 0xC0) {
        goto ret52;
    }
    if (temp <= 0xC0) {
        if (temp == 0x40) {
            goto ret52;
        }
        if (temp > 0x40) {
            goto ret53;
        }
        if (temp == 0) {
            goto ret54;
        }
        goto ret53;
    }
    if (temp == 0x140) {
        goto ret54;
    }
    goto ret53;
ret52:
    return 0x52;
ret53:
    return 0x53;
ret54:
    return 0x54;
}
