#include "ctx.h"

// Coin-table entries plus 5 for each Buzz race won (race flags 0x10, 0x1000).
int MemCard_SlotCoinCount_801377F8(unsigned char *entry, int flags)
{
    int count = 0;
    int i = count;
    int terminator = 0xFF;

    for (; i < 128; i++, entry += 2) {
        if (entry[0] == terminator)
            break;
        count++;
    }
    if (flags & 0x10)
        count += 5;
    if (flags & 0x1000)
        count += 5;
    return count;
}
