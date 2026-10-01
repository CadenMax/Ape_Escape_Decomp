#include "ctx.h"
#include "roommodel.h"
#include "player.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Vec2s {
    s16 x;
    s16 z;
    s16 unk4;
    s16 unk6;
} Vec2s;

typedef struct Vec3l {
    s32 x;
    s32 z;
    s32 d;
    s32 unkC;
} Vec3l;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

typedef struct Struct932A8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Struct932A8;

extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;

extern void func_8002FCE0(Vec8 *, void *);
extern void func_80030200(Vec8 *, Vec8 *);
extern u32 Math_PointToLineXZ_800934D8(Vec2s *, Vec2s *, s16, Vec3l *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

s32 Gimmick_SpinBarXUpdate_80140B84(Struct932A8 *bar) {
    Vec8 rot;
    Vec3l hit;
    Vec2s barPos;
    Vec2s playerPos;
    Unk8005815CSub *shape;
    s16 ang;
    s16 i;

    if (bar->unkC < 0) {
        return 0;
    }

    ang = bar->unk6 + bar->unkA;
    bar->unk6 = ang;
    if (ang > 0x1000) {
        bar->unk6 = ang - 0x1000;
    } else if (ang < 0) {
        bar->unk6 = ang + 0x1000;
    }

    rot.unk4 = 0;
    rot.unk2 = 0;
    rot.unk0 = bar->unk6;
    func_8002FCE0(&rot, (MATRIX *)D_800B4E24_roomModels[bar->unkC].mtx);

    if (bar->unk12 < (D_800B4E24_roomModels[bar->unkC].posX - D_800EC2C4_playerPosX >= 0 ?
        D_800B4E24_roomModels[bar->unkC].posX - D_800EC2C4_playerPosX :
        D_800EC2C4_playerPosX - D_800B4E24_roomModels[bar->unkC].posX)) return 0;

    barPos.x = D_800B4E24_roomModels[bar->unkC].posZ;
    barPos.z = D_800B4E24_roomModels[bar->unkC].posY;
    playerPos.x = D_800EC2A0_player.posZ;
    playerPos.z = D_800EC2A0_player.posY - D_800EC2A0_player.height / 2;
    for (i = 0; i < 2; i++) {
        ang = bar->unk6 + (i * 0x400);
        if (ang > 0x1000) ang -= 0x1000;
        if (Math_PointToLineXZ_800934D8(&barPos, &playerPos, -ang, &hit) > bar->unk10) continue;
        if (hit.d >= bar->unkE) continue;
        rot.unk0 = D_800EC2A0_player.posX - D_800B4E24_roomModels[bar->unkC].posX;
        rot.unk2 = D_800EC2A0_player.posY - hit.z;
        rot.unk4 = D_800EC2A0_player.posZ - hit.x;
        func_80030200(&rot, &rot);
        if (D_800B4E24_roomModels[bar->unkC].posX < D_800EC2A0_player.posX) i = -1;
        else i = 1;
        shape = Collision_AllocShape_80072280();
        if (shape != 0) {
            shape->unk18 = rot;
            shape->unk0 = D_800EC2A0_player.posX + (i << 6);
            shape->unk4 = D_800EC2A0_player.posY;
            shape->unk8 = D_800EC2A0_player.posZ;
            shape->unk20 = bar->unkE;
            shape->unk24 = 1;
            shape->unk26 = 0x203;
            Collision_Set_80071EA4(6, shape, 0);
        }
        break;
    }
    return 0;
}
