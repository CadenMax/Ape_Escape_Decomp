#include "ctx.h"
#include "player.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Shot {
    s16 x;                              // 0x00 position
    s16 y;                              // 0x02
    s16 z;                              // 0x04
    s16 vx;                             // 0x06 velocity
    s16 vy;                             // 0x08
    s16 vz;                             // 0x0A
    u16 timer;                          // 0x0C frames alive; 0 = free
    s16 owner;                          // 0x0E slot of the firing zako (D_800E6A20_zako index)
    s16 gravity;                        // 0x10 added to vy every frame: 0 aimed straight at Spike, 1 lob at long range (> 0x400), 2 lob along the heading, vy from Spike's distance (aimed 0; FirePair, the only caller here, always passes 1)
    s16 mayDropItem;                    // nonzero: when the shot hits the ground, EndShot drops item 1 with a 1 in 2 chance (FireShot's last argument; FirePair passes 1 for the side +0xC8 shot, 0 for -0xC8)
} Shot;

typedef struct Actor {
    char pad0[0x24];
    u16 posX;                           // 0x24 Zako.posX (low half)
    u16 unk26;
    u16 posY;                           // 0x28 Zako.posY (low half)
    u16 unk2A;
    u16 posZ;                           // 0x2C Zako.posZ (low half)
    char pad2E[0xAC - 0x2E];
    s16 heading;                        // 0xAC Zako.heading
    char padAE[0xB2 - 0xAE];
    s16 turnStep;                       // 0xB2 Zako.turnStep
    char padB4[0xCB - 0xB4];
    u8 slot;                            // 0xCB Zako.slot (own index in D_800E6A20_zako)
} Actor;

extern Shot D_80141DF0_type3FShots[];
extern Player D_800EC2A0_player;
extern u8 D_800E78B0_zakoTime;

extern s32 ZakoAI_Type3F_FindFreeShot_8013D2AC(void);
extern s16 rcos(s32);
extern s16 rsin(s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void VectorNormalSS(Vec3s *, Vec3s *);
extern void Obj_PlaySE_80055424(Actor *, s32);

void ZakoAI_Type3F_FireShot_8013D2E8(Actor *z, s16 side, s16 height, s16 fwd, s32 aimed, s32 mayDropItem) {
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
    { s32 _k = z->turnStep + 0x1000; ang = (z->heading + _k) % 0x1000; }
    s = rcos(ang);
    c = rsin(ang);
    { s32 p1 = s * fwd >> 12; s32 p2 = c * side >> 12;
    p->x = p2 + (z->posX + p1); }
    p->y = z->posY - height;
    { s32 p3 = c * fwd >> 12; s32 p4 = -(s * side) >> 12;
    p->z = p4 + (z->posZ + p3); }
    p->timer++;
    pl = &D_800EC2A0_player;
    dist = Vec_Length_80046638(pl->posX - p->x, 0, pl->posZ - p->z);

    if (aimed != 0) {
        if (dist > 0x400) {
            speed = 100;

            if (((D_800E78B0_zakoTime + 6) << 9) < dist) { // the ZAKO menu's "time" byte, used as a distance here
                speed = 50;
            }

            v.x = pl->posX - p->x;
            v.y = 0;
            v.z = pl->posZ - p->z;
            VectorNormalSS(&v, &v);
            p->vx = v.x / speed;
            t = 0x1000 / speed;
            p->vz = v.z / speed;
            n = dist / t;
            p->gravity = 1;

            if (n == 0) {
                p->vy = 0;
            } else {
                p->vy = (-(p->y + 0x80) + pl->posY) / n - n / 2;
            }
        } else {
            v.x = pl->posX - p->x;
            v.y = -(p->y + 0x80) + pl->posY;
            v.z = pl->posZ - p->z;
            VectorNormalSS(&v, &v);
            p->vx = v.x / 100;
            p->vy = v.y / 100;
            p->vz = v.z / 100;
            p->gravity = 0;
        }
    } else {
        n = dist / 85;
        p->gravity = 2;
        p->vx = s / 48;
        p->vz = c / 48;

        if (n == 0) {
            p->vy = 0;
        } else {
            d = -(p->y + 0x80) + pl->posY;
            if (d < -100) {
                d = -100;
            }

            p->vy = d / n - n;
        }
    }

    p->owner = (s8)z->slot;
    p->mayDropItem = mayDropItem;
    Obj_PlaySE_80055424(z, 0x77);
}
