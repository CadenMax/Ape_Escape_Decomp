#include "ctx.h"

typedef struct Unk800B4DC8 {
    u8 unk00[0x78];
    u8 unk78;
    u8 pad79[0xEC - 0x79];
    s16 unkEC;
    u8 padEE[0xF4 - 0xEE];
    u16 unkF4;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern void func_800331D0(s32);

void func_80036194(void) {
    Unk800B4DC8 *p = D_800B4DC8_curMonkey;

    if (p->unk78 != 0x3F) {
        p->unk78 = 0x3F;
        p->unkEC = p->unkF4;
        func_800331D0(0x3F);
    }
}
