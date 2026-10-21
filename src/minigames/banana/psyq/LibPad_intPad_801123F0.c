#include "ctx.h"
typedef struct { u8 pad[0xE]; u16 baud; } Reg; // SIO0 baud register (0x1F80104E)
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C54_padChanStop;
extern s32 D_80118C68_padVsyncFlag;
extern s32 D_80118C38_padIntExec;
extern s32 D_80118C34_padPorts;
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C44_padSioState;
extern s32 D_80118C48_padTotalCurr;
extern Reg *D_80118C64_sioRegs;
extern s32 D_8011CAF0_padRestPeriod[];
extern void (*D_80118C00_padFuncNextPort)(s32);
extern s32 LibPad_padInitSioMode_80112680(s32);
extern void LibPad_execIntState_80112894(s32);
// Psy-Q LIBPAD padmain.obj internal, a close variant of main's LIBPAD_PADMAIN_1AC (0.94 op match; 91 vs 100 instructions): the libpad VSync-time port service.
s32 LibPad_intPad_801123F0(void) {
    s32 *q;
    s32 v;
    D_80118C68_padVsyncFlag = 1;

    if (D_80118C50_padChanStart) {
        q = &D_8011CAF0_padRestPeriod[0];
        v = *q; if (v < 0x96) { *q = v + 1; }
    }

    if (D_80118C54_padChanStop == 0) {
        q = &D_8011CAF0_padRestPeriod[1];
        v = *q; if (v < 0x96) { *q = v + 1; }
    }

    if (D_80118C38_padIntExec) {
        if (D_80118C50_padChanStart <= D_80118C54_padChanStop) {
            D_80118C44_padSioState = 0;
            D_80118C40_padSioChan = D_80118C50_padChanStart;

            if (LibPad_padInitSioMode_80112680(D_80118C34_padPorts + D_80118C50_padChanStart * 0xF0) == 0) {
                D_80118C00_padFuncNextPort(0xFFFF);
            }

            D_80118C48_padTotalCurr = 0;

            while (D_80118C40_padSioChan <= D_80118C54_padChanStop) {
                LibPad_execIntState_80112894(D_80118C34_padPorts + D_80118C40_padSioChan * 0xF0);
            }

            D_80118C64_sioRegs->baud = 0x88;
        }
    }

    return 0;
}
