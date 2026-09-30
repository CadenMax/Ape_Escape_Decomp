#include "ctx.h"

extern s32 D_800B8DC0_zakoRoomKills[];

void Zako_ClearRoomKills_800509C4(void) {
    char *p;
    s32 i;

    i = 7;
    p = (char *) D_800B8DC0_zakoRoomKills;
    p = p + 0x1C;
    do {
        *(s32 *)p = 0;
        i -= 1;
        p -= 4;
    } while (i >= 0);
}
