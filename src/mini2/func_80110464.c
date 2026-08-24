#include "ctx.h"

extern u8 D_80100030;
extern u8 D_8014B7A0;
extern void func_801112FC(void *, void *);

void func_80110464(void) {
    func_801112FC(&D_80100030, &D_8014B7A0);
}
