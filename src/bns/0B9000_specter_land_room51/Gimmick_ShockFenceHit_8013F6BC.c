#include "ctx.h"
#include "player.h"

typedef struct Box {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Box;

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
extern Effect *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Effect *, s32);

s32 Gimmick_ShockFenceHit_8013F6BC(s16 kind, Box *box, s16 radius) {
    SVECTOR dir;
    VECTOR pos;
    Effect *fx;
    s16 mode;
    s32 size;

    mode = kind;
    if (box->unk0 - box->unk6 < D_800EC2A0_player.posX && D_800EC2A0_player.posX < box->unk0 + box->unk6 &&
        box->unk2 > D_800EC2A0_player.posY && box->unk2 - box->unk8 < D_800EC2A0_player.posY &&
        box->unk4 - box->unkA < D_800EC2A0_player.posZ && D_800EC2A0_player.posZ < box->unk4 + box->unkA) {
        if (kind == 5) {
            mode = D_800EC2A0_player.posX < box->unk0;
        } else if (kind == 6) {
            if (D_800EC2A0_player.posZ < box->unk4) {
                mode = 3;
            } else {
                mode = 2;
            }
        }
        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY;
        pos.vz = D_800EC2A0_player.posZ;
        size = radius;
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
            dir.vx = D_800EC2A0_player.posX - box->unk0;
            dir.vy = D_800EC2A0_player.posY - box->unk2;
            dir.vz = D_800EC2A0_player.posZ - box->unk4;
            func_80030200(&dir, &dir);
            pos.vx = box->unk0;
            pos.vy = box->unk2;
            pos.vz = box->unk4;
            size = box->unk6;
            break;
        }
        fx = Collision_AllocShape_80072280();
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
