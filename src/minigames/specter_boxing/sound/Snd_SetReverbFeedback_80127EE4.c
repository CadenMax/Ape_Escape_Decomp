#include "ctx.h"

extern unsigned short D_80170F30_sndReverbType;

void Snd_SetReverbFeedback_80127EE4(short value)
{
    volatile unsigned short *spu = (volatile unsigned short *)0x1F801C00;

    if (D_80170F30_sndReverbType == 7 || D_80170F30_sndReverbType == 8) {
        if (value < 128)
            spu[0x1CE / 2] = value * 0x8100 / 127;
    }
}
