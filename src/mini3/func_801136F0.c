#include "ctx.h"

typedef struct S_801136F0 {
    char pad0[0x24];
    s8 unk24;
    char pad25[0x2C - 0x25];
    void *unk2C;
    char pad30[0x35 - 0x30];
    s8 unk35;
    s8 unk36;
} S_801136F0;

// Psy-Q LIBPAD _padCmdParaMode (main 0x8002D8E4 slot, after PADCMD_AF4): queues command 0x43 with one parameter.
void func_801136F0(S_801136F0 *arg0, s8 arg1) {
    arg0->unk36 = 0x43;
    arg0->unk2C = &arg0->unk24;
    arg0->unk24 = arg1;
    arg0->unk35 = 1;
}
