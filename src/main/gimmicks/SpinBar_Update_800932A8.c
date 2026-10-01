#include "ctx.h"
#include "player.h"
#include "roommodel.h"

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
} Struct932A8;

extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;

extern void func_8002FCE0(Vec8 *, void *);
extern void func_80030200(Vec8 *, Vec8 *);
extern u32 Math_PointToLineXZ_800934D8(Vec2s *, Vec2s *, s16, Vec3l *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

s32 SpinBar_Update_800932A8(Struct932A8 *bar) {
    Vec8 v;
    Vec3l hit;
    Vec2s center;
    Vec2s pt;
    Unk8005815CSub *p;
    s16 ang;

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

    v.unk4 = 0;
    v.unk0 = 0;
    v.unk2 = bar->unk6;
    func_8002FCE0(&v, (MATRIX *)D_800B4E24_roomModels[bar->unkC].mtx);

    if (D_800B4E24_roomModels[bar->unkC].posY < D_800EC2A0_player.posY - D_800EC2A0_player.height) {
        return 0;
    }
    if (D_800EC2A0_player.posY < D_800B4E24_roomModels[bar->unkC].posY) {
        return 0;
    }

    center.x = D_800B4E24_roomModels[bar->unkC].posX;
    center.z = D_800B4E24_roomModels[bar->unkC].posZ;
    pt.x = D_800EC2A0_player.posX;
    pt.z = D_800EC2A0_player.posZ;
    if (Math_PointToLineXZ_800934D8(&center, &pt, -bar->unk6, &hit) > bar->unk10) {
        return 0;
    }

    if (hit.d < bar->unkE) {
        v.unk0 = D_800EC2A0_player.posX - hit.x;
        v.unk2 = D_800EC2A0_player.posY - D_800B4E24_roomModels[bar->unkC].posY;
        v.unk4 = D_800EC2A0_player.posZ - hit.z;
        func_80030200(&v, &v);
        p = Collision_AllocShape_80072280();
        if (p != 0) {
            p->unk18 = v;
            p->unk0 = hit.x;
            p->unk4 = D_800B4E24_roomModels[bar->unkC].posY;
            p->unk8 = hit.z;
            p->unk20 = bar->unkE;
            p->unk24 = 1;
            p->unk26 = 0x203;
            Collision_Set_80071EA4(6, p, 0);
        }
    }
    return 0;
}
