#include "ctx.h"
#include "rccar.h"

extern RCCar D_800F5AE0_rcCar;
extern void func_80072078(void *);

void func_8009954C(void) {
    if (D_800F5AE0_rcCar.active != 0) {
        D_800F5AE0_rcCar.active = 0;
        func_80072078(&D_800F5AE0_rcCar.posX);
    }
}
