#include "ctx.h"

short Snd_MaxVolume_80132920(short a, short b) {
    if (b < a) {
        return a;
    }

    return b;
}
