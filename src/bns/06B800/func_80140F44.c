#include "ctx.h"
#include "player.h"

typedef struct Sub88 {
    char pad0[4];
    u16 unk4;
} Sub88;

typedef struct Obj {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Sub88 *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Obj;

extern Player D_800EC2A0_player;
extern void func_80140E88(Obj *);
extern void Obj_TurnToward_8005687C(Obj *, s16, s16, s32, s32);

void func_80140F44(Obj *arg0) {
    arg0->unk80 = 3;
    arg0->unk7F = 1;
    arg0->unk5C = arg0->unk88->unk4;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
    func_80140E88(arg0);
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, 0x1000);
}
