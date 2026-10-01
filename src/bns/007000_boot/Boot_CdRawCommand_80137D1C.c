#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} CdCmd;

extern volatile u8 *D_80138450_cdIndexReg;
extern volatile u8 *D_80138454_cdCmdReg;
extern volatile u8 *D_80138458_cdParamReg;
extern volatile u8 *D_8013845C_cdIrqReg;
extern CdCmd D_80138428_cdCmdTable[];
extern u8 D_80138460_cdParams[];
extern u8 D_80138468_cdResponse[];

typedef union { volatile s32 *p; float f; } PF;
static inline void wait4(void) { s32 i; PF u; for (i = 0, u.f = 0; i < 4; i++) *u.p = i; }

// Probably reached from the decrypted code in D_80136B70_keySectors or not at all: nothing in the module or main references it.
s32 Boot_CdRawCommand_80137D1C(s32 arg0) {
    s32 cmd = arg0;
    s32 i;
    s32 n;
    u8 st;
    u8 cnt;
    s32 ret;
    s32 t;
    s32 u;
    volatile s32 *p;

    *D_80138450_cdIndexReg = 1;
    *D_8013845C_cdIrqReg = 7;
    wait4();
    *D_80138450_cdIndexReg = 1;
    *D_80138458_cdParamReg = 0x18;
    *D_80138450_cdIndexReg = 0;
    for (i = 0; i < D_80138428_cdCmdTable[cmd].unk1; i++) {
        *D_80138458_cdParamReg = D_80138460_cdParams[i];
    }
    *D_80138450_cdIndexReg = 0;
    st = 0;
    *D_80138454_cdCmdReg = D_80138428_cdCmdTable[cmd].unk0;
    n = 0;
    cnt = D_80138428_cdCmdTable[cmd].unk3;
    if (cnt != 0) {
        do {
            *D_80138450_cdIndexReg = 1;
            do {
                t = *D_8013845C_cdIrqReg & 7;
                u = *D_8013845C_cdIrqReg & 7;
                st = t;
                if (t == u) break;
            } while (1);
            if ((u8)st != 0) {
                n += (u8)st;
                *D_80138450_cdIndexReg = 1;
                *D_8013845C_cdIrqReg = 7;
                wait4();
            }
        } while (n < cnt);
    }
    ret = 0;
    if (st == 5) {
        ret = -1;
    }
    if (ret < 0) {
        *D_80138450_cdIndexReg = 1;
        *D_80138458_cdParamReg = 0x1F;
        return -1;
    }
    for (i = 0; i < D_80138428_cdCmdTable[cmd].unk2; i++) {
        D_80138468_cdResponse[i] = *D_80138454_cdCmdReg;
    }
    *D_80138450_cdIndexReg = 1;
    *D_80138458_cdParamReg = 0x1F;
    return 0;
}
