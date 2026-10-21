#include "ctx.h"

extern int Sound_CalcPosVolume_80087D64(void *, short, short *);
extern void Snd_SetSEVolScale_800A3650(short, short, short);

int Sound_SetSEPosVolume_80087C0C(int unused, short handle, short range, void *position)
{
    short volumes[2];

    if (handle < 0) {
        return -1;
    }

    if (Sound_CalcPosVolume_80087D64(position, range, volumes)) {
        Snd_SetSEVolScale_800A3650(handle, volumes[0], volumes[1]);
    } else {
        Snd_SetSEVolScale_800A3650(handle, 0, 0);
    }

    return 0;
}
