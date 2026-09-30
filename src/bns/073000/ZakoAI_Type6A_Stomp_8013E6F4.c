#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Sound_PlaySE_800878D0(s32);

void ZakoAI_Type6A_Stomp_8013E6F4(Zako *arg0) {
    s16 sp20[3];

    if (arg0->animFrame < ((Unk88Entry *)arg0->animTable)[arg0->anim].unk0 + 0x3F) {
        Zako_TurnToPlayer_8005698C(arg0);
        return;
    }
    if (arg0->animFrame < ((Unk88Entry *)arg0->animTable)[arg0->anim].unk2 - 0x14) {
        arg0->flags.w &= ~1;
        sp20[0] = arg0->posX;
        sp20[1] = arg0->posY;
        sp20[2] = arg0->posZ;
        Zako_AddHitSphereNear_80058240(arg0, 0x258, sp20[0], sp20[1], sp20[2], 1, 0x203);
        if (arg0->animFrame == ((Unk88Entry *)arg0->animTable)[arg0->anim].unk2 - 0x16) {
            sp20[1] += 0x50;
            Effect_Spawn_80069918(0x117, sp20);
            Sound_PlaySE_800878D0(0x67);
        }
    }
}
