#include "ctx.h"

typedef struct S_80113724 {
    char unk00[0x24];
    s8 unk24;
    char pad25[0x10];
    s8 unk35;
    s8 unk36;
} S_80113724;

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_B88 run: small command-setup helper.
void func_80113724(S_80113724 *arg0, s8 arg1) {
    arg0->unk36 = 0x4C;
    *(s8 **)((u8 *)arg0 + 0x2C) = &arg0->unk24;
    arg0->unk24 = arg1;
    arg0->unk35 = 1;
}
