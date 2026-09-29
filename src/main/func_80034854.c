#include "ctx.h"

typedef struct Unk800B4DC8 {
    char pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u16 unk68;
    u16 unk6A;
    u16 unk6C;
    u16 unk6E;
    char pad70[0x8];
    u8 unk78;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;

extern void func_800347F8(void);
extern s32 func_80033C54(void);
extern s32 func_80033C00(void);
extern void func_80030200(s16 *a, s16 *b);

void func_80034854(void) {
    Unk800B4DC8 *p;
    u8 state;

    func_800347F8();
    if (func_80033C54() != 0) {
        return;
    }
    if (D_800B4DC8_curMonkey->unk78 == 9) {
        return;
    }
    if (func_80033C00() != 0) {
        return;
    }
    p = D_800B4DC8_curMonkey;
    state = p->unk78;
    if (state == 0x29 || state == 0x2B) {
        return;
    }
    p->unk62 = 0;
    p->unk60 = p->unk68;
    p->unk64 = p->unk6C;
    func_80030200(&p->unk60, &p->unk60);
}
