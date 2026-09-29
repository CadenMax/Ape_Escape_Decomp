#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    char pad28[4];
    s32 unk2C;
    char pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x1A];
    s8 unk80;
    char pad81[0xE];
    s8 unk8F;
    char pad90[4];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[6];
    s16 unkA6;
    char padA8[6];
    s16 unkAE;
} Entity;

typedef struct Unk800EC2A0 {
    char pad0[0x24];
    s32 unk24;
    char pad28[4];
    s32 unk2C;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_80046638(s32, s32, s32);

void func_801412C4(Entity *arg0) {
    s32 dx;
    s32 dz;
    s32 speed;

    arg0->unk96 = -0x62;
    arg0->unk80 = 3;
    if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6) != 0) {
        dx = D_800EC2A0_player.unk24 - arg0->unk24;
        dz = D_800EC2A0_player.unk2C - arg0->unk2C;
    } else {
        dx = arg0->unk9A - arg0->unk24;
        dz = arg0->unk9E - arg0->unk2C;
    }
    if (((dx < 0 ? -dx : dx) >= 0x14) || ((dz < 0 ? -dz : dz) >= 0x14)) {
        func_80046638(dx, 0, dz);
    }
    speed = 0xA;
    arg0->unkAE = 0;
    arg0->unk8F = 0;
    arg0->unk94 = (arg0->unk60 * speed) >> 0xC;
    arg0->unk98 = (arg0->unk64 * speed) >> 0xC;
}
