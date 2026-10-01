#include "ctx.h"

short Snd_MonoMix_80126E00(short a, short b) {
    if (b < a) {
        return a;
    }
    return b;
}
