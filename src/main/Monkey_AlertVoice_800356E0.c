#include "ctx.h"
#include "monkey.h"

typedef struct Unk800B4DB0 {
    u16 unk0;
    u8 pad2[0x86];
} Unk800B4DB0;

extern Unk800B4DB0 *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

s32 Monkey_AlertVoice_800356E0(void) {
    s32 temp;

    temp = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].unk0;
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
