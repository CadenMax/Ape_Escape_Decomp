#include "ctx.h"

extern s16 D_80170F30_sndReverbType;
extern u16 D_8013590C_sndReverbTable[];

void Snd_SetReverbType_80127CE8(s16 arg0) {
    u16 *p = (u16 *)0x1F801C00;
    s16 idx;
    u16 i;
    s32 j;

    D_80170F30_sndReverbType = arg0;
    if (arg0 != 0) {
        idx = arg0 - 1;
        p[0xCD] = 0;
        p[0xCC] = 0;
        p[0xD5] |= 0x80;
        p[0xD1] = D_8013590C_sndReverbTable[idx * 33];
        for (i = 0; i < 32; i++) {
            p[0xE0 + i] = D_8013590C_sndReverbTable[idx * 33 + (j = i + 1)];
        }
    } else {
        p[0xC5] = 0;
        p[0xC4] = 0;
        p[0xC3] = 0;
        p[0xC2] = 0;
        p[0xD5] &= 0xFF7F;
    }
}
