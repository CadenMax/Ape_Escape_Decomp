#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;

extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void func_8013ECA8(Zako *, s32);
extern void func_8013EF94(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32, s32);
extern void func_8013EEF4(Zako *, s32, s32);
extern void func_8013ED00(Zako *, Zako *);
extern void func_8013EE30(Zako *, Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);

void func_8013EFF8(Zako *actor) {
    s32 state;
    Zako *other;
    u8 tmp;
    s32 phase;
    s32 frame;

    other = &D_800E6A20_zako[actor->unkCA];
    if (!((actor->flags.w >> 3) & 1)) {
        actor->unkA0 = 0x32;
        actor->turnSpeed = 0x44;
        actor->state = 1;
        actor->anim = 0;
        actor->animFrame = ((AnimEntry *)actor->animTable)->unk0;
        Zako_LoadModel_80052058(actor, 0xB2);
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
        func_8013ECA8(actor, (u8) (tmp + 1));
        func_8013EF94(actor);
        if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].unk2) {
            actor->state = 4;
            actor->anim = state;
            frame = ((AnimEntry *)actor->animTable)[1].unk0;
            actor->unkA8 = 0;
            actor->flags.w |= 0x10000;
            actor->animFrame = frame;
            Obj_Countdown_800558AC(actor, 0x14, frame);
            Zako_LoadModel_80052058(actor, 0xB0);
        }
        break;
    case 4:
        func_8013EEF4(actor, 1, 1);
        func_8013EE30(actor, other);
        break;
    case 6:
        if (actor->unkA8 != 0) {
            func_8013EEF4(actor, 0,
                          actor->animFrame < ((AnimEntry *)actor->animTable)[actor->anim].unk0 + 0x2A);
        } else {
            Zako_TurnToPlayer_8005698C(actor);
        }
        func_8013ED00(actor, other);
        func_8013EE30(actor, other);
        if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].unk2) {
            actor->state = 5;
            actor->anim = 1;
            actor->animFrame = ((AnimEntry *)actor->animTable)[1].unk0;
        }
        break;
    case 5:
        phase = (actor->unk8F + 1) % 4;
        actor->unk8F = phase;
        switch ((u8) phase) {
        case 0:
            actor->size = 0xA;
            Zako_LoadModel_80052058(actor, 0xB0);
            break;
        case 1:
            Zako_LoadModel_80052058(actor, 0xB1);
            break;
        case 2:
            Zako_LoadModel_80052058(actor, 0xB2);
            break;
        case 3:
            Zako_Kill_80051EB8(actor, 0);
            other->flags.w |= 1;
            break;
        }
        break;
    }
}
