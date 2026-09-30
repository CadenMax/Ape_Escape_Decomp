#include "ctx.h"

short Snd_MonoMix_80132920(short a, short b) {
    if (b < a) {
        return a;
    }
    return b;
}
