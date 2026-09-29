#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    char pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x14];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x10];
    u16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    char pad81[0x7];
    AnimEntry *unk88;
    char pad8C[0x10];
    s16 unk9C;
    char pad9E[0x2];
    s16 unkA0;
    char padA2[0x6];
    s16 unkA8;
    char padAA[0x6];
    s16 unkB0;
    char padB2[0x14];
    s16 unkC6;
    char padC8[0x5];
    u8 unkCD;
    char padCE[0xE];
    u8 unkDC;
    char padDD[0x3];
    u32 unkE0;
} Actor;

typedef struct Unk800EC2A0 {
    char pad00[0x28];
    s32 unk28;
} Unk800EC2A0;

extern void func_80055F3C(Actor *, s32);
extern void func_8013E5C4(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013E358(Actor *);
extern void func_80055E8C(Actor *, s32);
extern void func_8013E51C(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_8013E6F8(Actor *);
extern s32 func_8013E604(Actor *);
extern void func_8013E3AC(Actor *);

extern Unk800EC2A0 D_800EC2A0_player;
extern s32 D_800EC2C8;

void func_8013E7E8(Actor *actor) {
    Unk800EC2A0 *ptr;

    if (((actor->unkE0 >> 3) & 1) == 0) {
        actor->unk48 = 1;
        actor->unk4A = 0x103;
        actor->unkA0 = 0x32;
        actor->unk44 = 0x96;
        actor->unk46 = 0x82;
        actor->unkB0 = 0x5B;
        actor->unkCD = 2;
        actor->unkDC = 5;
        actor->unkA8 = 0;
        func_80055F3C(actor, 0xC);
        func_8013E5C4(actor);
        actor->unkE0 |= 8;
    }
    func_80058154(actor, actor->unk44);
    func_8013E358(actor);
    switch (actor->unk80) {
    case 1:
        func_80055E8C(actor, 0xC);
        func_8013E51C(actor, actor->unk9C);
        Obj_ApplyVelocity_80055510(actor);
        if (Obj_Countdown_800558AC(actor, -1) == 0) {
            if (Player_WithinXZ_80057114(actor->unk24, actor->unk2C, 0x500) != 0) {
                ptr = &D_800EC2A0_player;
                if (func_80056C78(actor, 0, 0, 0) >= ptr->unk28) {
                    if (actor->unk28 < ptr->unk28) {
                        actor->unk80 = 2;
                        actor->unkC6 = 0;
                    }
                }
            }
        }
        break;
    case 2:
        func_8013E6F8(actor);
        func_8013E51C(actor, D_800EC2C8 - 0x200);
        Obj_ApplyVelocity_80055510(actor);
        func_8013E604(actor);
        break;
    case 5:
        func_8013E6F8(actor);
        func_8013E51C(actor, D_800EC2C8 - 0x200);
        Obj_ApplyVelocity_80055510(actor);
        if (func_8013E604(actor) == 0) {
            if (Obj_Countdown_800558AC(actor, -1) == 0) {
                if (actor->unk7F == 1) {
                    if (actor->unk5C == actor->unk88[actor->unk7F].unk0 + 0x13) {
                        func_8013E3AC(actor);
                    }
                    if (actor->unk5C >= actor->unk88[actor->unk7F].unk2) {
                        func_8013E5C4(actor);
                    }
                } else {
                    if (actor->unk5C >= actor->unk88[actor->unk7F].unk2) {
                        actor->unk7F = 1;
                        actor->unk5C = actor->unk88[1].unk0;
                    }
                }
            }
        }
        break;
    }
}
