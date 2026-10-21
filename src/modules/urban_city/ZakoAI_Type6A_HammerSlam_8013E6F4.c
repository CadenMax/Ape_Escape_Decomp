#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Unk88Entry;

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Sound_PlaySE_800878D0(s32);

void ZakoAI_Type6A_HammerSlam_8013E6F4(Zako *z) {
    s16 pos[3];

    if (z->animFrame < ((Unk88Entry *)z->animTable)[z->anim].start + 0x3F) {
        Zako_TurnToPlayer_8005698C(z);
        return;
    }

    if (z->animFrame < ((Unk88Entry *)z->animTable)[z->anim].end - 0x14) {
        z->flags.w &= ~1;
        pos[0] = z->posX;
        pos[1] = z->posY;
        pos[2] = z->posZ;
        Zako_AddHitSphereNear_80058240(z, 0x258, pos[0], pos[1], pos[2], 1, 0x203);

        if (z->animFrame == ((Unk88Entry *)z->animTable)[z->anim].end - 0x16) {
            pos[1] += 0x50;
            Effect_Spawn_80069918(0x117, pos);
            Sound_PlaySE_800878D0(0x67);
        }
    }
}
