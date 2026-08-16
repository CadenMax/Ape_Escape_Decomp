#include "ctx.h"

typedef struct Unk800EC410 {
    u8 pad[0x8100];
    u32 unk8100;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern u8 D_800E78A4;

extern void func_80059B28(void);
extern void func_800511C4(void);
extern void func_8005E030(s32, s32);
extern void func_80051554(void);
extern void func_80050B24(void);

void func_80050C54(void) {
    func_80059B28();
    if (D_800E78A4 == 0) {
        if (!(D_800EC410.unk8100 & 4)) {
            func_800511C4();
        }
        func_8005E030(1, 0x10A0F0);
        func_80051554();
        func_80050B24();
    }
}
