#include "ctx.h"

void GalaxyMonkey_FormatNumber_8013DF34(int value, char *text)
{
    int i;
    int digit;
    text[8] = 0;

    for (i = 7; i >= 0; i--) {
        digit = value % 10;
        value /= 10;
        if (digit == 0 && value == 0 && i != 7) {
            text[i] = ' ';
        } else {
            text[i] = digit + '0';
        }
    }
}
