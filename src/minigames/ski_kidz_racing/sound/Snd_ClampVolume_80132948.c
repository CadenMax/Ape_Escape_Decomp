#include "ctx.h"

short Snd_ClampVolume_80132948(short limit, short value)
{
    short result = value;

    if (value & 0x8000) {
        value = -value;
        result = value;

        if (value > limit)
            result = limit;
        result |= 0x8000;
    } else {
        if (limit < value)
            result = limit;
    }

    return result;
}
