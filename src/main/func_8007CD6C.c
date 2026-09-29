#include "ctx.h"

typedef struct Struct800F51E0 {
    u8 pad0[0xA3];
    u8 unkA3;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;
extern void func_8006CE40(void);

void func_8007CD6C(s32 arg0) {
    if (D_800F51E0_gadgets.unkA3 != arg0) {
        func_8006CE40();
        D_800F51E0_gadgets.unkA3 = arg0;
    }
}
