#include "ctx.h"
#include "player.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    AnimEntry *unk88;
    u8 pad8C[0x8F - 0x8C];
    u8 unk8F;
    u8 pad90[0xA0 - 0x90];
    s16 unkA0;
    u8 padA2[0xA8 - 0xA2];
    s16 unkA8;
    u8 padAA[0xB0 - 0xAA];
    s16 unkB0;
    u8 padB2[0xC8 - 0xB2];
    u8 unkC8;
    u8 padC9;
    s8 unkCA;
    u8 padCB[0xE0 - 0xCB];
    u32 unkE0;
} Actor;

extern Actor D_800E6A20_zako[];
extern Player D_800EC2A0_player;

extern void func_80052058(Actor *, s32);
extern void Obj_TurnToward_8005687C(Actor *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8005698C(Actor *);
extern void func_8013ECA8(Actor *, s32);
extern void func_8013EF94(Actor *);
extern void Obj_Countdown_800558AC(Actor *, s32, s32);
extern void func_8013EEF4(Actor *, s32, s32);
extern void func_8013ED00(Actor *, Actor *);
extern void func_8013EE30(Actor *, Actor *);
extern void func_80051EB8(Actor *, s32);

void func_8013EFF8(Actor *actor) {
    s32 state;
    Actor *other;
    u8 tmp;
    s32 phase;
    s32 frame;

    other = &D_800E6A20_zako[actor->unkCA];
    if (!((actor->unkE0 >> 3) & 1)) {
        actor->unkA0 = 0x32;
        actor->unkB0 = 0x44;
        actor->unk80 = 1;
        actor->unk7F = 0;
        actor->unk5C = actor->unk88->unk0;
        func_80052058(actor, 0xB2);
        actor->unk24 = other->unk24;
        actor->unk2C = other->unk2C;
        actor->unk28 = other->unk28 - 0x96;
        actor->unk8F = 0;
        actor->unkC8 = 0xA;
        Obj_TurnToward_8005687C(actor,
                      (s16) ((u16) D_800EC2A0_player.posX - (u16) actor->unk24),
                      (s16) ((u16) D_800EC2A0_player.posZ - (u16) actor->unk2C),
                      0, 0x1000);
        Obj_PlaySE_80055424(actor, 0xB6);
        actor->unkE0 |= 8;
    }

    state = actor->unk80;
    switch (state) {
    case 1:
        func_8005698C(actor);
        tmp = actor->unk8F;
        actor->unk8F = tmp + 2;
        func_8013ECA8(actor, (u8) (tmp + 1));
        func_8013EF94(actor);
        if (actor->unk5C >= actor->unk88[actor->unk7F].unk2) {
            actor->unk80 = 4;
            actor->unk7F = state;
            frame = actor->unk88[1].unk0;
            actor->unkA8 = 0;
            actor->unkE0 |= 0x10000;
            actor->unk5C = frame;
            Obj_Countdown_800558AC(actor, 0x14, frame);
            func_80052058(actor, 0xB0);
        }
        break;
    case 4:
        func_8013EEF4(actor, 1, 1);
        func_8013EE30(actor, other);
        break;
    case 6:
        if (actor->unkA8 != 0) {
            func_8013EEF4(actor, 0,
                          actor->unk5C < actor->unk88[actor->unk7F].unk0 + 0x2A);
        } else {
            func_8005698C(actor);
        }
        func_8013ED00(actor, other);
        func_8013EE30(actor, other);
        if (actor->unk5C >= actor->unk88[actor->unk7F].unk2) {
            actor->unk80 = 5;
            actor->unk7F = 1;
            actor->unk5C = actor->unk88[1].unk0;
        }
        break;
    case 5:
        phase = (actor->unk8F + 1) % 4;
        actor->unk8F = phase;
        switch ((u8) phase) {
        case 0:
            actor->unkC8 = 0xA;
            func_80052058(actor, 0xB0);
            break;
        case 1:
            func_80052058(actor, 0xB1);
            break;
        case 2:
            func_80052058(actor, 0xB2);
            break;
        case 3:
            func_80051EB8(actor, 0);
            other->unkE0 |= 1;
            break;
        }
        break;
    }
}
