#include "ctx.h"

typedef struct Struct800E6990 {
    u8 pad0[0x46];
    u8 unk46;
} Struct800E6990;

extern Struct800E6990 D_800E6990;
extern s32 func_8005AB8C(void);
extern void func_800878D0(s32);

void func_8004B4D8(void) {
    if ((D_800E6990.unk46 != 1) && (func_8005AB8C() == 0)) {
        D_800E6990.unk46 = 1;
        func_800878D0(4);
    }
}
