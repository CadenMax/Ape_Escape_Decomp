#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;

extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Mechanism_GetState_8005BB7C(s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);

// ZAKO types 0x35 and 0x62: stands turning toward Spike; removed once progress byte 5 reaches 5, or in room 0x4C once spawn entry 6's state reaches 5.
void ZakoAI_Type35_Update_8013DC1C(Zako *self) {
    if (((self->flags.w >> 3) & 1) == 0) {
        self->shadowSize = 0x64;
        self->turnSpeed = 0x5B;
        self->anim = 0;
        self->flags.w &= ~0x1000;
        self->animFrame = *self->animTable;
        self->flags.w |= 8;
    }

    if ((Save_ProgressByte_8009648C(5) >= 5) ||
        ((Mechanism_GetState_8005BB7C(6) >= 5) && (D_800EC410_game.room == 0x4C))) {
        Zako_Kill_80051EB8(self, 0);
    } else {
        Zako_TurnToPlayer_8005698C(self);
    }
}
