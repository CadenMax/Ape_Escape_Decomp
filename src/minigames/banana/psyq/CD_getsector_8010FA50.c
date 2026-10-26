#include "ctx.h"
#include "mini3_libcd.h"

extern volatile u8 *D_801179B8_cdReg0;
extern volatile u8 *D_801179C4_cdReg3;
extern volatile u32 *D_801179C8_comDelay;
extern volatile u32 *D_801179EC_cdDelay;
extern volatile u32 *D_801179F0_dmaDpcrCd;
extern volatile u32 *D_801179F4_cdDmaMadr;
extern volatile u32 *D_801179F8_cdDmaBcr;
extern volatile u32 *D_801179FC_cdDmaChcr;

s32 CD_getsector_8010FA50(u32 madr, u32 size) {
    *D_801179B8_cdReg0 = 0;
    *D_801179C4_cdReg3 = 0x80;
    *D_801179EC_cdDelay = 0x20943;
    *D_801179C8_comDelay = 0x1323;
    *D_801179F0_dmaDpcrCd |= 0x8000;
    *D_801179F4_cdDmaMadr = madr;
    *D_801179F8_cdDmaBcr = size | 0x10000;

    while (!(*D_801179B8_cdReg0 & 0x40)) {
    }

    *D_801179FC_cdDmaChcr = 0x11000000;
    while (*D_801179FC_cdDmaChcr & 0x1000000) {
    }

    *D_801179C8_comDelay = 0x1325;
    return 0;
}
