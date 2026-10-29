#include "ctx.h"
#include "mini3_libcd.h"

typedef struct {
    u8 pad0[0x180];
    u16 mainVolL;                       // SpuRegs.mainVolL (include/sound.h)
    u16 mainVolR;                       // SpuRegs.mainVolR (include/sound.h)
    u8 pad184[0x1AA - 0x184];
    u16 ctrl;                           // SpuRegs.ctrl (include/sound.h)
    u8 pad1AC[0x1B0 - 0x1AC];
    u16 cdVolL;                         // SpuRegs.cdVolL (include/sound.h)
    u16 cdVolR;                         // SpuRegs.cdVolR (include/sound.h)
    u8 pad1B4[0x1B8 - 0x1B4];
    u16 curVolL;                        // SpuRegs.curVolL (include/sound.h)
    u16 curVolR;                        // SpuRegs.curVolR (include/sound.h)
} SpuRegs;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern volatile SpuRegs *D_801179CC_spuRegs;

s32 CD_initvol_8010F5CC(void) {
    u8 c[4];

    if (D_801179CC_spuRegs->curVolL == 0 && D_801179CC_spuRegs->curVolR == 0) {
        D_801179CC_spuRegs->mainVolL = 0x3FFF;
        D_801179CC_spuRegs->mainVolR = 0x3FFF;
    }

    D_801179CC_spuRegs->cdVolL = 0x3FFF;
    D_801179CC_spuRegs->cdVolR = 0x3FFF;
    D_801179CC_spuRegs->ctrl = 0xC001;
    c[2] = 0x80;
    c[0] = 0x80;
    c[3] = 0;
    c[1] = 0;
    *D_801179B8_cdReg0 = 2;
    *D_801179C0_cdReg2 = c[0];
    *D_801179C4_cdReg3 = c[1];
    *D_801179B8_cdReg0 = 3;
    *D_801179BC_cdReg1 = c[2];
    *D_801179C0_cdReg2 = c[3];
    *D_801179C4_cdReg3 = 0x20;
    return 0;
}
