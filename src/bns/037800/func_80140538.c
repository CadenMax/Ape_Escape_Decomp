#include "ctx.h"

typedef struct Unk80140538 {
    s8 unk00[0x7C];
    s8 unk7C;
} Unk80140538;

extern void func_800881F8(s32);

void func_80140538(Unk80140538 *arg0) {
    func_800881F8(arg0->unk7C);
}
