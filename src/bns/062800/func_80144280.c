#include "ctx.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Actor;

typedef struct Ent38 {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x38 - 0xC];
} Ent38;

typedef struct Glob {
    u8 pad0[0x8214];
    Ent38 *unk8214;
} Glob;

typedef struct Cam {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x16];
    s16 unk46;
} Cam;

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

extern Glob D_800EC410;
extern Cam D_800EC2A0_player;
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
#define ABS(x) __builtin_abs(x)

s32 func_80144280(Actor *arg0) {
    u8 unused[16];
    SVECTOR rot;
    VECTOR pos;
    Ent38 *ent;
    Eff *p;

    ent = &D_800EC410.unk8214[arg0->unk4];
    if (ent->unk6 >= ABS(D_800EC2A0_player.x - ent->x)) {
        if (ent->unkA >= ABS(D_800EC2A0_player.z - ent->z)) {
            if (ABS((D_800EC2A0_player.y - D_800EC2A0_player.unk46 / 2) - (ent->y - ent->unk8 / 2)) <= ent->unk8 / 2 + D_800EC2A0_player.unk46 / 2) {
                rot.vy = 0;
                rot.vz = 0;
                if (D_800EC2A0_player.x < ent->x) {
                    rot.vx = -0x1000;
                    pos.vx = D_800EC2A0_player.x + 0x40;
                } else {
                    rot.vx = 0x1000;
                    pos.vx = D_800EC2A0_player.x - 0x40;
                }
                pos.vy = D_800EC2A0_player.y;
                pos.vz = D_800EC2A0_player.z;
                p = func_80072280();
                if (p != 0) {
                    p->rot = rot;
                    p->pos.vx = pos.vx;
                    p->pos.vy = pos.vy;
                    p->pos.vz = pos.vz;
                    p->unk20 = 0x80;
                    p->unk24 = 1;
                    p->unk26 = 0x202;
                    Collision_Set_80071EA4(6, p, 0);
                }
            }
        }
    }
    return 0;
}
