#include "ctx.h"

extern s16 D_801806F0_sndReverbType;
extern u16 D_8013FF40_sndReverbTable[];

void Snd_SetReverbType_80133808(s16 type) {
    u16 *spu;
    u16 *dst;
    u16 i;
    s16 t;
    s32 k;

    spu = (u16 *)0x1F801C00;
    D_801806F0_sndReverbType = type;

    if (type != 0) {
        t = type - 1;
        spu[0xCD] = 0;
        spu[0xCC] = 0;
        spu[0xD5] |= 0x80;
        spu[0xD1] = D_8013FF40_sndReverbTable[t * 0x21];

        for (i = 0; i < 0x20; i++) {
            dst = &spu[0xE0 + i];
            k = i + 1;
            *dst = D_8013FF40_sndReverbTable[t * 0x21 + k];
        }

        return;
    }

    spu[0xC5] = 0;
    spu[0xC4] = 0;
    spu[0xC3] = 0;
    spu[0xC2] = 0;
    spu[0xD5] &= 0xFF7F;
}
