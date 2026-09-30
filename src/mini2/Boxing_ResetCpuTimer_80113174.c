#include "ctx.h"

typedef struct S_80113174_sub {
    u8 pad0[0xC];
    u16 unkC;
} S_80113174_sub;

typedef struct S_80113174 {
    u8 pad0[0x778];
    S_80113174_sub *unk778;
    u8 pad77C[0x784 - 0x77C];
    u16 unk784;
} S_80113174;

void Boxing_ResetCpuTimer_80113174(S_80113174 *arg0) {
    arg0->unk784 = arg0->unk778->unkC;
}
