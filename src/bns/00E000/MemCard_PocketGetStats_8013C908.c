#include "ctx.h"
#include "game.h"

extern short Save_TotalMonkeysCaught_80096390(int);
extern Game D_800EC410;
extern unsigned char D_800F51E0_gadgets[];
extern short D_8013F614[];

int MemCard_PocketGetStats_8013C908(void) {
    D_8013F614[0] = Save_TotalMonkeysCaught_80096390(0);
    D_8013F614[1] = D_800EC410.lives;
    D_8013F614[2] = D_800EC410.unk815C;
    D_8013F614[3] = D_800EC410.unk815E;
    D_8013F614[4] = D_800F51E0_gadgets[0xA1];
    D_8013F614[5] = D_800F51E0_gadgets[0xA2];
    return 0;
}
