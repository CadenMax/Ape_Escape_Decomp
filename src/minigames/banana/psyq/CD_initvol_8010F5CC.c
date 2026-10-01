#include "ctx.h"

typedef struct {
    u8 pad0[0x180];
    u16 unk180;
    u16 unk182;
    u8 pad184[0x1AA - 0x184];
    u16 unk1AA;
    u8 pad1AC[0x1B0 - 0x1AC];
    u16 unk1B0;
    u16 unk1B2;
    u8 pad1B4[0x1B8 - 0x1B4];
    u16 unk1B8;
    u16 unk1BA;
} SpuRegs;

extern volatile SpuRegs *D_801179CC_spuRegs;
extern volatile u8 *D_801179B8_cdReg0;
extern volatile u8 *D_801179BC_cdReg1;
extern volatile u8 *D_801179C0_cdReg2;
extern volatile u8 *D_801179C4_cdReg3;

s32 CD_initvol_8010F5CC(void) {
    u8 c[4];

    if (D_801179CC_spuRegs->unk1B8 == 0 && D_801179CC_spuRegs->unk1BA == 0) {
        D_801179CC_spuRegs->unk180 = 0x3FFF;
        D_801179CC_spuRegs->unk182 = 0x3FFF;
    }
    D_801179CC_spuRegs->unk1B0 = 0x3FFF;
    D_801179CC_spuRegs->unk1B2 = 0x3FFF;
    D_801179CC_spuRegs->unk1AA = 0xC001;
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
