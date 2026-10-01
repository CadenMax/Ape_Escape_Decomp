#include "ctx.h"

extern void func_800227F0(int a0);
extern void func_80020AD0(void);
extern u16 D_800E3948_cardRetries;

void Card_Init_80010AF0(void) {
    func_800227F0(0);
    func_80020AD0();
    D_800E3948_cardRetries = 0;
}
