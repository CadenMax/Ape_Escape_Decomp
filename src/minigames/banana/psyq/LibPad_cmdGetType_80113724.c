#include "ctx.h"

typedef struct S_80113724 {
    char unk00[0x24];
    s8 cmdParam;                        // one-byte command parameter
    char pad25[7];
    s8 *unk2C;                          // set to &cmdParam
    char pad30[5];
    s8 cmdLen;                          // command data length
    s8 cmd;                             // pending command byte, 0 = plain read
} S_80113724;

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_B88 run, with cmd/cmdLen one byte lower (0x36/0x35 vs main's 0x37/0x36): small command-setup helper.
void LibPad_cmdGetType_80113724(S_80113724 *p, s8 val) {
    p->cmd = 0x4C;
    p->unk2C = &p->cmdParam;
    p->cmdParam = val;
    p->cmdLen = 1;
}
