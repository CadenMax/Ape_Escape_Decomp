#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct XZ {
    s16 x;
    s16 z;
} XZ;

typedef struct Spawn {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Spawn;

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;

extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void Effect_Break_8006AAC0(SVECTOR *, s32, s32);
extern void Camera_DisableAllZones_8004BD2C(void);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void func_8002FCE0(SVECTOR *, s32);
extern u32 Math_PointToLineXZ_800934D8(XZ *, XZ *, s16, VECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Spawn *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Spawn *, s32);

// Probably the "Propeller" of room 0x1D's letter (message 30, PAL .bin 0x2A7508), which the HitBreak machine
// (entry 4, unk14 = 5 = this entry) keeps moving; its bar hits Spike through Collision_Set(6, ...).
s32 Gimmick_SpinBarUpdate_80140484(Ctrl *c) {
    SVECTOR v;
    VECTOR w;
    XZ a;
    XZ b;
    RoomObj *obj;
    RoomModel *node;
    Spawn *sp;
    s32 dx, dz;
    u32 r;

    if (c->unkC < 0) {
        return 0;
    }
    if (c->state != 0) {
        return 0;
    }
    obj = &D_800EC410_game.roomObjs[c->unk4];
    if (c->unkA == 0) {
        Sound_StopSE_80088144(0xB1, c->unk14);
        Sound_StopSE_80088144(0xB2, c->unk16);
        Sound_PlaySE_800878D0(0xB3);
        Sound_PlaySE_800878D0(0xB4);
        obj->flags |= 0x8000;
        c->state = 1;
        D_800B4E24_roomModels[c->unkC].areaMask = 0;
        dx = c->unk10 / 2 * func_8002FB70(c->unk6) / 4096;
        dz = c->unk10 / 2 * func_8002FC40(c->unk6) / 4096;
        v.vx = D_800B4E24_roomModels[c->unkC].posX + dx;
        v.vz = D_800B4E24_roomModels[c->unkC].posZ + dz;
        v.vy = D_800B4E24_roomModels[c->unkC].posY;
        Effect_Break_8006AAC0(&v, c->unkC, 1);
        v.vx = D_800B4E24_roomModels[c->unkC].posX - dx;
        v.vz = D_800B4E24_roomModels[c->unkC].posZ - dz;
        Effect_Break_8006AAC0(&v, c->unkC, 1);
        Camera_DisableAllZones_8004BD2C();
        return 0;
    }
    Sound_SetSEPosVolume_80087C0C(0xB1, c->unk14, 0x1800, obj);
    Sound_SetSEPosVolume_80087C0C(0xB2, c->unk16, 0x1800, obj);
    if (c->unkA > 0) {
        obj->unk2C = -0x1000 / c->unkA;
    } else {
        obj->unk2C = 0;
    }
    c->unk6 += c->unkA;
    if (c->unk6 > 0x1000) {
        c->unk6 -= 0x1000;
    } else if (c->unk6 < 0) {
        c->unk6 += 0x1000;
    }
    v.vz = 0;
    v.vx = 0;
    v.vy = c->unk6;
    func_8002FCE0(&v, D_800B4E24_roomModels[c->unkC].mtx);
    node = (RoomModel *)((c->unkC << 5) + (u32)D_800B4E24_roomModels);
    if (node->posY < D_800EC2A0_player.posY - D_800EC2A0_player.height) {
        return 0;
    }
    if (D_800EC2A0_player.posY < node->posY) {
        return 0;
    }
    a.x = node->posX;
    a.z = D_800B4E24_roomModels[c->unkC].posZ;
    b.x = D_800EC2A0_player.posX;
    b.z = D_800EC2A0_player.posZ;
    r = Math_PointToLineXZ_800934D8(&a, &b, -c->unk6, &w);
    if (c->unk10 < r) {
        return 0;
    }
    if (w.vz < c->unkE) {
        v.vy = 0;
        v.vx = D_800EC2A0_player.posX - w.vx;
        v.vz = D_800EC2A0_player.posZ - w.vy;
        func_80030200(&v, &v);
        sp = Collision_AllocShape_80072280();
        if (sp != 0) {
            sp->unk18 = v;
            sp->unk0 = w.vx;
            sp->unk4 = D_800B4E24_roomModels[c->unkC].posY;
            sp->unk8 = w.vy;
            sp->unk20 = c->unkE;
            sp->unk24 = 1;
            sp->unk26 = 0x202;
            Collision_Set_80071EA4(6, sp, 0);
        }
    }
    return 0;
}
