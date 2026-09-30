#include "ctx.h"

extern u8 D_800BCE00[8];
extern u16 D_8015DA18[];
extern u16 D_8015E1E8[];
extern u8 D_80140258[];

u8 *Ski_FormatTime_8010198C(s16 *arg0) {
    u16 v;

    if (arg0[0] < 0x3E8) {
        v = D_8015DA18[arg0[0]];
        D_800BCE00[0] = (v & 0xF00) ? ((v >> 8) & 0xF) + 0x2F : 0x20;
        D_800BCE00[1] = (v & 0xF0) ? ((v >> 4) & 0xF) + 0x2F : 0x20;
        D_800BCE00[2] = (v & 0xF) + 0x2F;
        D_800BCE00[3] = 0x2E;
        v = D_8015E1E8[arg0[1]];
        D_800BCE00[7] = 0;
        D_800BCE00[4] = ((v >> 8) & 0xF) + 0x2F;
        D_800BCE00[5] = ((v >> 4) & 0xF) + 0x2F;
        D_800BCE00[6] = (v & 0xF) + 0x2F;
        return D_800BCE00;
    }
    return D_80140258;
}
