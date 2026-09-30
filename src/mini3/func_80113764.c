#include "ctx.h"

typedef struct S_80113764 {
    s8 unk00[0x24];
    s8 unk24;
    s8 pad25[0x7];
    void *unk2C;
    s8 pad30[0x5];
    s8 unk35;
    s8 unk36;
} S_80113764;

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_BC8 run: small command-setup helper.
void func_80113764(S_80113764 *arg0, s8 arg1) {
    arg0->unk36 = 0x47;
    arg0->unk2C = &arg0->unk24;
    arg0->unk24 = arg1;
    arg0->unk35 = 1;
}
