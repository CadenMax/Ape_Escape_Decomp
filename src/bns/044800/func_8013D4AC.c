#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x80 - 0x66];
    s8 unk80;
    char pad81[0xA8 - 0x81];
    s16 unkA8;
    char padAA[0xAE - 0xAA];
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
} Actor;

extern s32 func_80055390(Actor *, s32);
extern s32 func_80056C78(Actor *, s32, s32, s32);

void func_8013D4AC(Actor *actor) {
    SVECTOR vel;
    s16 speed;
    s16 timer;

    timer = actor->unkAE;
    if (timer != 0) {
        if (timer >= 11) {
            speed = actor->unkA8 * 2;
        } else {
            speed = actor->unkA8 * timer / 10 * 2;
        }

        if (actor->unkB2 > 0) {
            vel.vx = (actor->unk64 * speed) >> 12;
            vel.vz = -(actor->unk60 * speed) >> 12;
        } else {
            vel.vx = -(actor->unk64 * speed) >> 12;
            vel.vz = (actor->unk60 * speed) >> 12;
        }

        if (func_80055390(actor, 0) == 0) {
            actor->unk24 += vel.vx;
            actor->unk2C += vel.vz;
            actor->unk28 = (s16)func_80056C78(actor, 0, 0, 0);
        }
    } else {
        actor->unk80 = 1;
    }
}
