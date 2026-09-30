#include "ctx.h"

// // Maps shape bits 0xF00 (0, 0x400, 0x800, 0xC00) to a diagonal orientation 0-3.
s32 Collision_DiagonalOrient_800777AC(s32 flags) {
    switch (flags & 0xF00) {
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
