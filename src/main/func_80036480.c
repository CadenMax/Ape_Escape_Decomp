#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad0[0x28];
    u16 unk28;
    char pad2A[0x78 - 0x2A];
    u8 unk78;
    char pad79[0xE3 - 0x79];
    u8 unkE3;
    u16 unkE4;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_800331D0(s32);
extern void func_80036B98(void);

void func_80036480(void) {
    Struct800B4DC8 *p;

    p = D_800B4DC8_curMonkey;
    if (p->unk78 != 0x2A) {
        p->unk78 = 0x2A;
        func_800331D0(0x2A);
        D_800B4DC8_curMonkey->unkE3 = 0;
        p = D_800B4DC8_curMonkey;
        p->unkE4 = p->unk28;
        func_80036B98();
    }
}
