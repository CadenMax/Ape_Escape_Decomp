#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} GameState;

extern GameState D_800EC410;

extern void func_8013FB20(s32);
extern void func_80086860(s32);

s32 func_80072A2C(void) {
    if (D_800EC410.unk812C == 0x1B) {
        func_8013FB20(1);
    }
    func_80086860(1);
    return 0;
}
