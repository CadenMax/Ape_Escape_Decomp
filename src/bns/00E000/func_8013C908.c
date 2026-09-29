#include "ctx.h"

extern short func_80096390(int);
extern unsigned short D_800EC410[];
extern unsigned char D_800F51E0_gadgets[];
extern short D_8013F614[];

int func_8013C908(void) {
    D_8013F614[0] = func_80096390(0);
    D_8013F614[1] = D_800EC410[0x8144 / 2];
    D_8013F614[2] = D_800EC410[0x815C / 2];
    D_8013F614[3] = D_800EC410[0x815E / 2];
    D_8013F614[4] = D_800F51E0_gadgets[0xA1];
    D_8013F614[5] = D_800F51E0_gadgets[0xA2];
    return 0;
}
