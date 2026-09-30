#include "ctx.h"
#include "game.h"
#include "gadget.h"

extern short Save_TotalMonkeysCaught_80096390(int);
extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern short D_8013F614_counts[];

int MemCard_PocketGetStats_8013C908(void) {
    D_8013F614_counts[0] = Save_TotalMonkeysCaught_80096390(0);
    D_8013F614_counts[1] = D_800EC410_game.lives;
    D_8013F614_counts[2] = D_800EC410_game.unk815C;
    D_8013F614_counts[3] = D_800EC410_game.unk815E;
    D_8013F614_counts[4] = D_800F51E0_gadgets.slingAmmoA;
    D_8013F614_counts[5] = D_800F51E0_gadgets.slingAmmoB;
    return 0;
}
