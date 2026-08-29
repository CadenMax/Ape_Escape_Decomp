#include "ctx.h"

typedef struct Unk80141290 {
    u8 unk00[0x8F];
    s8 unk8F;
} Unk80141290;

extern void func_80052058(Unk80141290 *arg0, s32 arg1);

void func_80141290(Unk80141290 *arg0) {
    func_80052058(arg0, 6);
    arg0->unk8F = 0;
}
