#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern void Zako_SetTypeModel_80052058(Zako *, s32);

void ZakoAI_Type09_SelectModel_8013D904(Zako *e) {
    s32 anim;

    if (e->anim == 4) {
        anim = 0x9D;
    } else if ((e->anim == 0xA) && ((D_800EC410_game.frame % 6) < 3) &&
               ((*(u16 *)((u8 *)e->animTable + e->anim * 4) + 0x14) < e->animFrame)) {
        anim = 0x9D;
    } else if ((e->anim == 6) || (e->anim == 0xC) || (e->anim == 8)) {
        anim = 0x9E;
    } else {
        anim = 9;
    }

    if (anim != e->unkDD) {
        Zako_SetTypeModel_80052058(e, anim);
        e->unkDD = anim;
    }
}
