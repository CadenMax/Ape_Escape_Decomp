#include "ctx.h"
#include "player.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Shot {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Shot;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0xAC - 0x2E];
    s16 unkAC;
    char padAE[0xB2 - 0xAE];
    s16 unkB2;
    char padB4[0xCB - 0xB4];
    u8 unkCB;
} Actor;

extern Shot D_80141DF0_type3FShots[];
extern Player D_800EC2A0_player;
extern u8 D_800E78B0;

extern s32 ZakoAI_Type3F_FindFreeShot_8013D2AC(void);
extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void func_80030200(Vec3s *, Vec3s *);
extern void Obj_PlaySE_80055424(Actor *, s32);

void ZakoAI_Type3F_FireShot_8013D2E8(Actor *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    Vec3s v;
    Shot *p;
    Player *pl;
    s32 idx;
    s32 ang;
    s16 s;
    s16 c;
    s32 dist;
    s32 speed;
    s32 t;
    s32 n;
    s32 d;
    s32 y;

    idx = ZakoAI_Type3F_FindFreeShot_8013D2AC();
    if (idx == -1) {
        return;
    }
    p = &D_80141DF0_type3FShots[idx];
    { s32 _k = arg0->unkB2 + 0x1000; ang = (arg0->unkAC + _k) % 0x1000; }
    s = func_8002FC40(ang);
    c = func_8002FB70(ang);
    { s32 p1 = s * arg3 >> 12; s32 p2 = c * arg1 >> 12;
    p->unk0 = p2 + (arg0->unk24 + p1); }
    p->unk2 = arg0->unk28 - arg2;
    { s32 p3 = c * arg3 >> 12; s32 p4 = -(s * arg1) >> 12;
    p->unk4 = p4 + (arg0->unk2C + p3); }
    p->unkC++;
    pl = &D_800EC2A0_player;
    dist = Vec_Length_80046638(pl->posX - p->unk0, 0, pl->posZ - p->unk4);
    if (arg4 != 0) {
        if (dist > 0x400) {
            speed = 100;
            if (((D_800E78B0 + 6) << 9) < dist) {
                speed = 50;
            }
            v.x = pl->posX - p->unk0;
            v.y = 0;
            v.z = pl->posZ - p->unk4;
            func_80030200(&v, &v);
            p->unk6 = v.x / speed;
            t = 0x1000 / speed;
            p->unkA = v.z / speed;
            n = dist / t;
            p->unk10 = 1;
            if (n == 0) {
                p->unk8 = 0;
            } else {
                p->unk8 = (-(p->unk2 + 0x80) + pl->posY) / n - n / 2;
            }
        } else {
            v.x = pl->posX - p->unk0;
            v.y = -(p->unk2 + 0x80) + pl->posY;
            v.z = pl->posZ - p->unk4;
            func_80030200(&v, &v);
            p->unk6 = v.x / 100;
            p->unk8 = v.y / 100;
            p->unkA = v.z / 100;
            p->unk10 = 0;
        }
    } else {
        n = dist / 85;
        p->unk10 = 2;
        p->unk6 = s / 48;
        p->unkA = c / 48;
        if (n == 0) {
            p->unk8 = 0;
        } else {
            d = -(p->unk2 + 0x80) + pl->posY;
            if (d < -100) {
                d = -100;
            }
            p->unk8 = d / n - n;
        }
    }
    p->unkE = (s8)arg0->unkCB;
    p->unk12 = arg5;
    Obj_PlaySE_80055424(arg0, 0x77);
}
