#include "ctx.h"

extern unsigned short D_800F76B0_sndReverbType;

void Snd_SetReverbFeedback_800A230C(short value)
{
    volatile unsigned short *spu = (volatile unsigned short *)0x1F801C00;

    if (D_800F76B0_sndReverbType == 7 || D_800F76B0_sndReverbType == 8) {
        if (value < 128)
            spu[0x1CE / 2] = value * 0x8100 / 127;
    }
}
