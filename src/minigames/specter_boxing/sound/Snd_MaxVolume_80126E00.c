#include "ctx.h"

short Snd_MaxVolume_80126E00(short a, short b) {
    if (b < a) {
        return a;
    }

    return b;
}
