#include "ctx.h"

typedef struct Unk800F5AE0 {
    u8 pad0[0x24];
    u8 unk24[0x4C];
    s32 unk70;
} Unk800F5AE0;

extern Unk800F5AE0 D_800F5AE0_rcCar;
extern void func_80072078(void *);

void func_8009954C(void) {
    if (D_800F5AE0_rcCar.unk70 != 0) {
        D_800F5AE0_rcCar.unk70 = 0;
        func_80072078(D_800F5AE0_rcCar.unk24);
    }
}
