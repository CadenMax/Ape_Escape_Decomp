#include "ctx.h"

typedef struct S_80113710 {
    u8 pad0[0x2C];
    s32 cmdData;                        // command data
    u8 pad30[0x5];
    u8 cmdLen;                          // command data length
    u8 cmd;                             // pending command byte, 0 = plain read
} S_80113710;

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_B74 run, with the port-struct byte fields one lower (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: small command-setup helper.
void LibPad_cmdPadInfo_80113710(S_80113710 *p) {
    p->cmd = 0x45;
    p->cmdData = 0;
    p->cmdLen = 0;
}
