#include "ctx.h"

extern unsigned char *Save_GetCoinTable_800963C8(void);

int Save_CountCoins_80084AD4(void)
{
    unsigned char *result = Save_GetCoinTable_800963C8();
    int count = 0;
    int i = count;
    int terminator = 0xFF;
    unsigned char *entry = result;

    for (; i < 128; i++, entry += 2) {
        if (entry[0] == terminator)
            break;
        count++;
    }

    return count;
}
