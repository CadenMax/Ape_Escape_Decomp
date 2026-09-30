#include "ctx.h"
#include "player.h"

typedef struct Actor {
    char pad00[0x24];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x50];
    u8 unk80;
    char pad81[0x2F];
    s16 unkB0;
    char padB2[0x14];
    u16 unkC6;
} Actor;

extern Player D_800EC2A0_player;

extern void func_8013E6A8(u16 *, s32, s32);
extern void Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_80056220(Actor *, s32);

void func_8013E6F8(Actor *arg0) {
    s32 dx;
    s32 dy;
    s32 limit;

    limit = 0x9C3F;
    dx = D_800EC2A0_player.posX - arg0->unk24;
    dy = D_800EC2A0_player.posZ - arg0->unk2C;
    if (((dx * dx) + (dy * dy)) <= limit) {
        func_8013E6A8(&arg0->unkC6, 0x14, 0);
        if (arg0->unk80 != 5) {
            arg0->unk80 = 5;
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
    } else {
        func_8013E6A8(&arg0->unkC6, 0x14, 1);
        Obj_TurnToward_8005687C(arg0, dx, dy, 0, arg0->unkB0);
    }
    func_80056220(arg0, (s32) (arg0->unkC6 << 0x10) >> 0x13);
}
