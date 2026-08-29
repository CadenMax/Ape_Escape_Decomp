#include "ctx.h"

typedef struct Unk8013D834 {
    u8 unk00[0x50];
    u32 unk50;
} Unk8013D834;

extern void func_80055424(Unk8013D834 *, s32);

void func_8013D834(Unk8013D834 *arg0) {
    if ((arg0->unk50 >> 28) == 0xB) {
        func_80055424(arg0, 0x15);
    }
}
