#include "ctx.h"
#include "mini3_libpad.h"

extern SioRegs *D_80118C64_sioRegs;
extern volatile s32 *D_80118C60_intrStat;
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C58_padFixResult[];
extern void (*D_80118C20_padFuncRecvAuto)(void *);
extern void (*D_80118C24_padFuncClrCmdNo)(void *);
extern void setRC2wait(s32);
extern void LibPad_padWaitRXready_80112DF8(void);

// Psy-Q LIBPAD _padInitSioMode (main 0x8002C420, same slot between _padStopCom and PADMAIN_794): SIO0 reset, mode 0xD, baud 0x88.
s32 LibPad_padInitSioMode_80112680(PadPort *p) {
    s32 n;

    D_80118C64_sioRegs->ctrl = 0x40;
    D_80118C64_sioRegs->ctrl = 0;
    D_80118C64_sioRegs->mode = 0xD;
    D_80118C64_sioRegs->baud = 0x88;
    setRC2wait(p->curId == 8 ? 0x50 : 0x91);
    D_80118C64_sioRegs->ctrl = D_80118C40_padSioChan ? 0x3003 : 0x1003;

    if (D_80118C58_padFixResult[D_80118C40_padSioChan] >= 0) {
        while (D_80118C58_padFixResult[D_80118C40_padSioChan] > 0) {
            n = --D_80118C58_padFixResult[D_80118C40_padSioChan];
            D_80118C20_padFuncRecvAuto(p->unkC + n * 240);
        }

        if (D_80118C58_padFixResult[D_80118C40_padSioChan] == 0) {
            D_80118C58_padFixResult[D_80118C40_padSioChan] = -1;
            D_80118C20_padFuncRecvAuto(p);
            D_80118C24_padFuncClrCmdNo(p);
        }
    }

    if (D_80118C64_sioRegs->stat & 0x200) {
        D_80118C64_sioRegs->ctrl |= 0x10;

        if (D_80118C64_sioRegs->stat & 0x200) {
            D_80118C64_sioRegs->data = 1;
            LibPad_padWaitRXready_80112DF8();
            D_80118C64_sioRegs->data;
            return 0;
        }

        *D_80118C60_intrStat = ~0x80;
    }

    do { do { do {
    if (p->unk50 != 0 && p->cmd != 0) {
        return 0;
    }
    } while (0); } while (0); } while (0);

    *p->rxRaw = 0;
    return 1;

}
