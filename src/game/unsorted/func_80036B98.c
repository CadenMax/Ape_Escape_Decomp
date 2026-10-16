#include "ctx.h"

typedef struct {
    char pad[0xF0];
    s16 unkF0;
    char pad2[0x248 - 0xF0 - 2];
    s32 unk248;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8;
extern void func_80033028(Struct800B4DC8 *, s32);
extern void func_800392BC(void);

void func_80036B98(void) {
    // register asm("a1"): one copy of the 0xBFFFFFFF mask serves both the AND and the call argument; needed for the byte match
    register s32 mask asm("a1");
    Struct800B4DC8 *s0;
    s32 v0;

    mask = 0xBFFFFFFF;
    s0 = D_800B4DC8;
    v0 = s0->unk248 & mask;
    v0 = v0 & 0xFFFCFFFF;
    s0->unkF0 = 0;
    s0->unk248 = v0 | 0x10000;
    func_80033028(s0, mask);
    func_800392BC();
}
