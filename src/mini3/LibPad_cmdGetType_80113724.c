#include "ctx.h"

typedef struct S_80113724 {
    char unk00[0x24];
    s8 unk24;
    char pad25[0x10];
    s8 unk35;
    s8 unk36;
} S_80113724;

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_B88 run: small command-setup helper.
void LibPad_cmdGetType_80113724(S_80113724 *p, s8 val) {
    p->unk36 = 0x4C;
    *(s8 **)((u8 *)p + 0x2C) = &p->unk24;
    p->unk24 = val;
    p->unk35 = 1;
}
