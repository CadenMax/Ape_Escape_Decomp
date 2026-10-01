#include "ctx.h"

extern unsigned short D_80170F30_sndReverbType;

void Snd_SetReverbDelay_80127E3C(short value)
{
    volatile unsigned short *spu = (volatile unsigned short *)0x1F801C00;
    int first;
    int second;

    if (D_80170F30_sndReverbType == 7 || D_80170F30_sndReverbType == 8) {
        if (value < 128) {
            first = value * 0x2000 / 127;
            second = value * 0x1000 / 127;
            spu[0x1D4 / 2] = first - 1;
            spu[0x1D6 / 2] = second - 1;
            spu[0x1D8 / 2] = second + 5;
            spu[0x1E0 / 2] = second + 5;
            spu[0x1F4 / 2] = second + 4;
            spu[0x1F6 / 2] = second + 2;
        }
    }
}
