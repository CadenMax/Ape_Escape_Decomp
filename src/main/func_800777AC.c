#include "ctx.h"

s32 func_800777AC(s32 arg0) {
    switch (arg0 & 0xF00) {
    case 0x000:
        return 0;
    case 0x400:
        return 1;
    case 0x800:
        return 2;
    case 0xC00:
        return 3;
    }
    return 0;
}
