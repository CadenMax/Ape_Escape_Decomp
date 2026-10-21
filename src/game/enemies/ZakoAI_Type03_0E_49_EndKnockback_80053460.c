#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(Zako *arg0);
extern void Zako_SetVelY_8005327C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);

// ZakoAI types 0x03/0x0E/0x49: once the knockback has ended (flags bit 20, set by Zako_UpdateKnockback) clear it and restore the hit size; a type 0x49 that sees the player hops toward it (state 10: two hops, then the leap), every other case returns home
void ZakoAI_Type03_0E_49_EndKnockback_80053460(Zako *z) {
    u32 flags;

    flags = z->flags.w;
    if ((flags >> 0x14) & 1) {
        z->flags.w = flags & 0xFFEFFFFF;
        z->radius = 0x5A;
        z->height = 0xE4;

        if ((Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x600) != 0) && (z->type == 0x49)) {
            z->state = 0xA;
            z->unk8F = 0;
            Zako_SetVelY_8005327C(z, -0x2A);
            return;
        }

        ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(z);
        z->turnSpeed = 0x5B;
    }
}
