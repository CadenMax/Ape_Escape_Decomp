#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} AnimEntry;

extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type18_EmergeEffect_8013ECA8(Zako *, s32);
extern void ZakoAI_Type18_EmergeModels_8013EF94(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32, s32);
extern void ZakoAI_Type18_Fly_8013EEF4(Zako *, s32, s32);
extern void ZakoAI_Type18_AttackHit_8013ED00(Zako *, Zako *);
extern void ZakoAI_Type18_CheckRange_8013EE30(Zako *, Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);

// ZAKO type 0x18: comes out of its type-0x60 spawner (models 0xB2, 0xB1, 0x18, 0xB3, then 0xB0, with effect 0x2D each frame), flies at Spike, attacks when within 0x200 (SE 0x1A, hit sphere 0x12C), and after the attack, or when Spike is beyond 0x600 or the spawner's life is 0, steps through models 0xB0-0xB2 and is killed, which re-arms the spawner.
void ZakoAI_Type18_Update_8013EFF8(Zako *actor) {
    s32 state;
    Zako *other;
    u8 tmp;
    s32 phase;
    s32 frame;

    other = &D_800E6A20_zako[actor->parent];

    if (!((actor->flags.w >> 3) & 1)) {
        actor->shadowSize = 0x32;
        actor->turnSpeed = 0x44;
        actor->state = 1;
        actor->anim = 0;
        actor->animFrame = ((AnimEntry *)actor->animTable)->start;
        Zako_SetTypeModel_80052058(actor, 0xB2);
        actor->posX = other->posX;
        actor->posZ = other->posZ;
        actor->posY = other->posY - 0x96;
        actor->unk8F = 0;
        actor->size = 0xA;
        Obj_TurnToward_8005687C(actor,
                      (s16) ((u16) D_800EC2A0_player.posX - (u16) actor->posX),
                      (s16) ((u16) D_800EC2A0_player.posZ - (u16) actor->posZ),
                      0, 0x1000);
        Obj_PlaySE_80055424(actor, 0xB6);
        actor->flags.w |= 8;
    }

    state = actor->state;
    switch (state) {
    case 1:
        Zako_TurnToPlayer_8005698C(actor);
        tmp = actor->unk8F;
        actor->unk8F = tmp + 2;
        ZakoAI_Type18_EmergeEffect_8013ECA8(actor, (u8) (tmp + 1));
        ZakoAI_Type18_EmergeModels_8013EF94(actor);

        if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
            actor->state = 4;
            actor->anim = state;
            frame = ((AnimEntry *)actor->animTable)[1].start;
            actor->unkA8 = 0;
            actor->flags.w |= 0x10000;
            actor->animFrame = frame;
            Obj_Countdown_800558AC(actor, 0x14, frame);
            Zako_SetTypeModel_80052058(actor, 0xB0);
        }
        break;
    case 4:
        ZakoAI_Type18_Fly_8013EEF4(actor, 1, 1);
        ZakoAI_Type18_CheckRange_8013EE30(actor, other);
        break;
    case 6:
        if (actor->unkA8 != 0) {
            ZakoAI_Type18_Fly_8013EEF4(actor, 0,
                          actor->animFrame < ((AnimEntry *)actor->animTable)[actor->anim].start + 0x2A);
        } else {
            Zako_TurnToPlayer_8005698C(actor);
        }

        ZakoAI_Type18_AttackHit_8013ED00(actor, other);
        ZakoAI_Type18_CheckRange_8013EE30(actor, other);

        if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
            actor->state = 5;
            actor->anim = 1;
            actor->animFrame = ((AnimEntry *)actor->animTable)[1].start;
        }
        break;
    case 5:
        phase = (actor->unk8F + 1) % 4;
        actor->unk8F = phase;

        switch ((u8) phase) {
        case 0:
            actor->size = 0xA;
            Zako_SetTypeModel_80052058(actor, 0xB0);
            break;
        case 1:
            Zako_SetTypeModel_80052058(actor, 0xB1);
            break;
        case 2:
            Zako_SetTypeModel_80052058(actor, 0xB2);
            break;
        case 3:
            Zako_Kill_80051EB8(actor, 0);
            other->flags.w |= 1;
            break;
        }
        break;
    }
}
