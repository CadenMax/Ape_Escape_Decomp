#include "ctx.h"

extern s32 func_80033240(s32 a);

typedef struct {
    u8 pad[0x242];
    u16 unk242;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;

void func_800359D4(void) {
    func_80033240(0x34);
    D_800B4DC8_curMonkey->unk242 = (u16) (D_800B4DC8_curMonkey->unk242 + 1);
}
