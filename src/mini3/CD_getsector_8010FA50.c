#include "ctx.h"

extern volatile u8 *D_801179B8;
extern volatile u8 *D_801179C4;
extern volatile u32 *D_801179C8;
extern volatile u32 *D_801179EC;
extern volatile u32 *D_801179F0;
extern volatile u32 *D_801179F4;
extern volatile u32 *D_801179F8;
extern volatile u32 *D_801179FC;

s32 CD_getsector_8010FA50(u32 madr, u32 size) {
    *D_801179B8 = 0;
    *D_801179C4 = 0x80;
    *D_801179EC = 0x20943;
    *D_801179C8 = 0x1323;
    *D_801179F0 |= 0x8000;
    *D_801179F4 = madr;
    *D_801179F8 = size | 0x10000;
    while (!(*D_801179B8 & 0x40)) {
    }
    *D_801179FC = 0x11000000;
    while (*D_801179FC & 0x1000000) {
    }
    *D_801179C8 = 0x1325;
    return 0;
}
