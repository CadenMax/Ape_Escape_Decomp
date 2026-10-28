#include "ctx.h"
#include "ski.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
u8 D_80140338_timeStrBuf[8] = { 0 };
extern u8 D_80140258_noTimeStr[];

u8 *Ski_FormatTime_8010198C(SkiTime *time) {
    u16 v;

    if (time->seconds < 0x3E8) {
        v = D_8015DA18_secondsDigits[time->seconds];
        D_80140338_timeStrBuf[0] = (v & 0xF00) ? ((v >> 8) & 0xF) + 0x2F : 0x20;
        D_80140338_timeStrBuf[1] = (v & 0xF0) ? ((v >> 4) & 0xF) + 0x2F : 0x20;
        D_80140338_timeStrBuf[2] = (v & 0xF) + 0x2F;
        D_80140338_timeStrBuf[3] = 0x2E;
        v = D_8015E1E8_ticksDigits[time->ticks];
        D_80140338_timeStrBuf[7] = 0;
        D_80140338_timeStrBuf[4] = ((v >> 8) & 0xF) + 0x2F;
        D_80140338_timeStrBuf[5] = ((v >> 4) & 0xF) + 0x2F;
        D_80140338_timeStrBuf[6] = (v & 0xF) + 0x2F;
        return D_80140338_timeStrBuf;
    }

    return D_80140258_noTimeStr;
}
