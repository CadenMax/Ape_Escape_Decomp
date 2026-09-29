#include "ctx.h"

typedef struct Unk800B4DC8 {
    char pad0[0x78];
    u8 unk78;
    char pad79[0x96 - 0x79];
    s16 unk96;
    char pad98[0xEC - 0x98];
    s16 unkEC;
    char padEE[0xF4 - 0xEE];
    u16 unkF4;
    char padF6[0x128 - 0xF6];
    s16 unk128;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern void func_800331D0();

void func_8003614C(void) {
    Unk800B4DC8 *p = D_800B4DC8_curMonkey;

    if (p->unk78 != 0x3E) {
        p->unk96 = 0;
        p->unk128 = 0x32;
        p->unk78 = 0x3E;
        p->unkEC = p->unkF4;
        func_800331D0(p, 0x3E);
    }
}
