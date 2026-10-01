#include "ctx.h"

typedef struct S_80113710 {
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x5];
    u8 unk35;
    u8 unk36;
} S_80113710;

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_B74 run: small command-setup helper.
void LibPad_cmdPadInfo_80113710(S_80113710 *p) {
    p->unk36 = 0x45;
    p->unk2C = 0;
    p->unk35 = 0;
}
