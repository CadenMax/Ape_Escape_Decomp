#include "ctx.h"

typedef struct {
    u8 pad00[4];
    u16 unk4;
} UnkEntry;

typedef struct {
    u8 pad0[0x822C];
    u8 *unk822C;
} D_800EC410_t;

extern D_800EC410_t D_800EC410;
extern void func_80015C54(s32 arg0, void *arg1);

void func_80015CE8(s32 arg0, s32 arg1) {
    arg1 = ((UnkEntry *)(D_800EC410.unk822C + arg1 * 4))->unk4;
    func_80015C54(arg0, D_800EC410.unk822C + arg1 * 4);
}
