#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type6B_DyingBlast_8013D9A8(Zako *);

void ZakoAI_Type6B_DyingBlasts_8013DAC8(Zako *z, u8 unused1, void *unused2) {
    if (((D_800EC410_game.frame % 5) == 0) || ((D_800EC410_game.frame % 17) == 0)) {
        ZakoAI_Type6B_DyingBlast_8013D9A8(z);
    }
}
