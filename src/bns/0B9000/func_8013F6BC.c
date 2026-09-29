#include "ctx.h"

typedef struct Box {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Box;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Player;

typedef struct Effect {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[0x2];
    s16 unk24;
    s16 unk26;
} Effect;

extern Player D_800EC2A0_player;

extern void func_80030200(SVECTOR *, SVECTOR *);
extern Effect *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Effect *, s32);

s32 func_8013F6BC(s16 arg0, Box *arg1, s16 arg2) {
    SVECTOR dir;
    VECTOR pos;
    Effect *fx;
    s16 mode;
    s32 size;

    mode = arg0;
    if (arg1->unk0 - arg1->unk6 < D_800EC2A0_player.unk24 && D_800EC2A0_player.unk24 < arg1->unk0 + arg1->unk6 &&
        arg1->unk2 > D_800EC2A0_player.unk28 && arg1->unk2 - arg1->unk8 < D_800EC2A0_player.unk28 &&
        arg1->unk4 - arg1->unkA < D_800EC2A0_player.unk2C && D_800EC2A0_player.unk2C < arg1->unk4 + arg1->unkA) {
        if (arg0 == 5) {
            mode = D_800EC2A0_player.unk24 < arg1->unk0;
        } else if (arg0 == 6) {
            if (D_800EC2A0_player.unk2C < arg1->unk4) {
                mode = 3;
            } else {
                mode = 2;
            }
        }
        pos.vx = D_800EC2A0_player.unk24;
        pos.vy = D_800EC2A0_player.unk28;
        pos.vz = D_800EC2A0_player.unk2C;
        size = arg2;
        dir.vz = 0;
        dir.vy = 0;
        dir.vx = 0;
        switch (mode) {
        case 0:
            dir.vx = 0x1000;
            pos.vx -= 0x40;
            break;
        case 1:
            dir.vx = -0x1000;
            pos.vx += 0x40;
            break;
        case 2:
            dir.vz = 0x1000;
            pos.vz -= 0x40;
            break;
        case 3:
            dir.vz = -0x1000;
            pos.vz += 0x40;
            break;
        case 4:
            dir.vx = D_800EC2A0_player.unk24 - arg1->unk0;
            dir.vy = D_800EC2A0_player.unk28 - arg1->unk2;
            dir.vz = D_800EC2A0_player.unk2C - arg1->unk4;
            func_80030200(&dir, &dir);
            pos.vx = arg1->unk0;
            pos.vy = arg1->unk2;
            pos.vz = arg1->unk4;
            size = arg1->unk6;
            break;
        }
        fx = func_80072280();
        if (fx != 0) {
            fx->unk18 = dir;
            fx->unk0 = pos.vx;
            fx->unk4 = pos.vy;
            fx->unk8 = pos.vz;
            fx->unk24 = 0x401;
            fx->unk20 = size;
            fx->unk26 = 0x202;
            Collision_Set_80071EA4(6, fx, 0);
        }
    }
    return 0;
}
