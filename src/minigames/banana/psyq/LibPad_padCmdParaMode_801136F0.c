#include "ctx.h"

typedef struct S_801136F0 {
    char pad0[0x24];
    s8 cmdParam;                        // one-byte command parameter
    char pad25[0x2C - 0x25];
    void *cmdData;                      // command data
    char pad30[0x35 - 0x30];
    s8 cmdLen;                          // command data length
    s8 cmd;                             // pending command byte, 0 = plain read
} S_801136F0;

// Psy-Q LIBPAD _padCmdParaMode (main 0x8002D8E4 slot, after PADCMD_AF4): queues command 0x43 with one parameter.
void LibPad_padCmdParaMode_801136F0(S_801136F0 *p, s8 mode) {
    p->cmd = 0x43;
    p->cmdData = &p->cmdParam;
    p->cmdParam = mode;
    p->cmdLen = 1;
}
