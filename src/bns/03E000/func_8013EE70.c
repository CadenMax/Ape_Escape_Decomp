#include "ctx.h"

typedef struct Actor {
    char pad[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    char pad2[0x28];
    s16 unkD4;
} Actor;

typedef struct Unk800EC2A0 {
    char pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;
extern s32 func_80046638(s32, s32, s32, s32);
extern void func_80056258(Actor *, s16, s16, s16, s16);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern int abs(int);

void func_8013EE70(Actor *actor) {
    s16 temp_a3;
    s16 range;
    s32 dist;
    s32 var;

    temp_a3 = actor->unk9A;
    dist = func_80046638(D_800EC2A0_player.unk24 - temp_a3, 0, D_800EC2A0_player.unk2C - actor->unk9E, temp_a3);
    range = actor->unkA6;
    var = (dist > range + 0x600) ? 8 : ((dist < range) ? 0x20 : (((0x600 - dist) / 64) + 8));
    func_80056258(actor, actor->unk9A, actor->unk9E, actor->unkA6, var);
    if (abs(actor->unkAA - actor->unkD4) > 0x800) {
        Obj_PlaySE_80055424(actor, 0x2B);
    }
    actor->unkD4 = actor->unkAA;
}
