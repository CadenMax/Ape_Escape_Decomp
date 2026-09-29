#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    s32 unk28;
    u16 unk2C;
    char pad2E[0x44 - 0x2E];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    AnimEntry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0x9C - 0x90];
    u16 unk9C;
    s16 unk9E;
    s16 unkA0;
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 unkB0;
    char padB2[0xBC - 0xB2];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    char padC2[0xCD - 0xC2];
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

typedef struct Player {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Player;

extern Player D_800EC2A0_player;

extern void func_80055F3C(Actor *, s32);
extern void func_80058154(Actor *, s32);
extern s32 func_8013F384(Actor *);
extern void func_80055E8C(Actor *, s32);
extern void func_80055BBC(Actor *, s32);
extern void func_8013F17C(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern void func_8013F12C(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013F260(Actor *);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_8013F0A0(Actor *);
extern void func_8013F19C(Actor *);
extern void func_80054240(Actor *);

void func_8013F408(Actor *actor) {
    u8 state;
    u8 count;
    u8 idx;

    if (!((actor->unkE0 >> 3) & 1)) {
        actor->unkA0 = 0x32;
        actor->unkB0 = 0x5B;
        actor->unk44 = 0x3C;
        actor->unk48 = 0x201;
        actor->unk4A = -0x7EFD;
        actor->unk46 = 0x64;
        actor->unkCD = 1;
        actor->unkDC = 1;
        actor->unk9C -= 0xC8;
        actor->unk28 = (s16) actor->unk9C;
        actor->unk7F = 0;
        actor->unkE0 &= ~0x1000;
        actor->unk5C = actor->unk88->unk0;
        func_80055F3C(actor, 8);
        actor->unkE0 |= 8;
    }
    func_80058154(actor, actor->unk44);
    if (func_8013F384(actor) == 0) {
        state = actor->unk80;
        switch (state) {
        case 1:
            func_80055E8C(actor, 8);
            func_80055BBC(actor, 8);
            func_8013F17C(actor);
            if (Obj_Countdown_800558AC(actor, -1) == 0) {
                if (func_800567D8(actor, 0x168, -0x1000, 0x400) != 0) {
                    func_8013F12C(actor);
                }
            }
            break;
        case 2:
            Obj_TurnToward_8005687C(actor, (s16) (D_800EC2A0_player.unk24 - actor->unk24), (s16) (D_800EC2A0_player.unk2C - actor->unk2C), 0, 0x1000);
            if ((s32) actor->unk5C >= (s32) (actor->unk88[actor->unk7F].unk2 - 0xA)) {
                actor->unk80 = 3;
                actor->unkA8 = 0;
                actor->unkE0 |= 0x10000;
                actor->unkBC = D_800EC2A0_player.unk24;
                actor->unkC0 = D_800EC2A0_player.unk2C;
                actor->unkBE = D_800EC2A0_player.unk28 - 0xC8;
                actor->unk8F = 0;
            }
            break;
        case 3:
            count = actor->unk8F;
            if (count < 3) {
                actor->unk8F = count + 1;
                if ((u8) (count + 1) == state) {
                    Obj_PlaySE_80055424(actor, 0xA6);
                }
            }
            func_8013F260(actor);
            if (func_80056C78(actor, 0, 0, 0) < actor->unk28) {
                func_8013F0A0(actor);
            } else {
                idx = actor->unk7F;
                if ((u32) actor->unk5C >= (u32) actor->unk88[idx].unk2) {
                    if (idx == 2) {
                        actor->unk7F = 4;
                        actor->unk5C = actor->unk88[4].unk0;
                    }
                }
            }
            break;
        case 4:
            func_8013F19C(actor);
            break;
        }
        func_80054240(actor);
    }
}
