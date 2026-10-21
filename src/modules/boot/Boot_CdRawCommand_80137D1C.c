#include "ctx.h"

typedef struct {
    u8 command;                         // byte written to the CD command register (0x1F801801 with index 0)
    u8 paramCount;                      // parameter bytes written before the command
    u8 responseCount;                   // response bytes read after the command
    u8 unk3;                            // interrupt total to wait for: the loop adds each IRQ type (0x1F801803 & 7) until the sum reaches unk3 (3 or 5 in the table); a last IRQ type of 5 returns -1
} CdCmd;

extern volatile u8 *D_80138450_cdIndexReg;
extern volatile u8 *D_80138454_cdCmdReg;
extern volatile u8 *D_80138458_cdParamReg;
extern volatile u8 *D_8013845C_cdIrqReg;
extern CdCmd D_80138428_cdCmdTable[];
extern u8 D_80138460_cdParams[];
extern u8 D_80138468_cdResponse[];

typedef union { volatile s32 *p; float f; } PF;
// float union: the null pointer then is not the same constant as i = 0, so it gets its own register
// (a plain `volatile s32 *p = 0` shares one); needed for the byte match
static inline void wait4(void) { s32 i; PF u; for (i = 0, u.f = 0; i < 4; i++) *u.p = i; }

// Sends command D_80138428_cdCmdTable[cmdIndex] straight to the CD registers and reads its response.
// Nothing in the module or main references it.
s32 Boot_CdRawCommand_80137D1C(s32 cmdIndex) {
    s32 cmd = cmdIndex; // copy of the argument: naming the parameter cmd moves it from t0 to t1; needed for the byte match
    s32 i;
    s32 n;
    u8 st;
    u8 cnt;
    s32 ret;
    s32 t;
    s32 u;

    *D_80138450_cdIndexReg = 1;
    *D_8013845C_cdIrqReg = 7;
    wait4();
    *D_80138450_cdIndexReg = 1;
    *D_80138458_cdParamReg = 0x18; // with index 1 the parameter port is the interrupt-enable register
    *D_80138450_cdIndexReg = 0;

    for (i = 0; i < D_80138428_cdCmdTable[cmd].paramCount; i++) {
        *D_80138458_cdParamReg = D_80138460_cdParams[i];
    }

    *D_80138450_cdIndexReg = 0;
    st = 0;
    *D_80138454_cdCmdReg = D_80138428_cdCmdTable[cmd].command;
    n = 0;
    cnt = D_80138428_cdCmdTable[cmd].unk3;
    while (n < cnt) {
        *D_80138450_cdIndexReg = 1;

        for (;;) {
            t = *D_8013845C_cdIrqReg & 7;
            u = *D_8013845C_cdIrqReg & 7;
            st = t;

            if (t == u) break;
        }

        if (st != 0) {
            n += st;
            *D_80138450_cdIndexReg = 1;
            *D_8013845C_cdIrqReg = 7;
            wait4();
        }
    }

    // ret flag rather than returning inside `if (st == 5)`: the direct form is 4 instructions shorter
    ret = 0;

    if (st == 5) {
        ret = -1;
    }

    if (ret < 0) {
        *D_80138450_cdIndexReg = 1;
        *D_80138458_cdParamReg = 0x1F;
        return -1;
    }

    for (i = 0; i < D_80138428_cdCmdTable[cmd].responseCount; i++) {
        D_80138468_cdResponse[i] = *D_80138454_cdCmdReg; // read back, the command port is the response FIFO
    }

    *D_80138450_cdIndexReg = 1;
    *D_80138458_cdParamReg = 0x1F;
    return 0;
}
