#include "ctx.h"

extern void MemCardInit(int a0);
extern void MemCardStart(void);
extern u16 D_800E3948_cardRetries;

void Card_Init_80010AF0(void) {
    MemCardInit(0);
    MemCardStart();
    D_800E3948_cardRetries = 0;
}
