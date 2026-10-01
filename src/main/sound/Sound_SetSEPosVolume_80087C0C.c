#include "ctx.h"

extern int Sound_CalcPosVolume_80087D64(void *, short, short *);
extern void Snd_SetSEVolScale_800A3650(short, short, short);

int Sound_SetSEPosVolume_80087C0C(int unused, short channel, short value, void *position)
{
    short volumes[2];
    if (channel < 0) {
        return -1;
    }
    if (Sound_CalcPosVolume_80087D64(position, value, volumes)) {
        Snd_SetSEVolScale_800A3650(channel, volumes[0], volumes[1]);
    } else {
        Snd_SetSEVolScale_800A3650(channel, 0, 0);
    }
    return 0;
}
