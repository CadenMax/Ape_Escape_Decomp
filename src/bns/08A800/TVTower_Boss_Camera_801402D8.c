#include "ctx.h"
#include "player.h"

typedef struct Cam {
    s16 cx;
    s16 cy;
    s16 cz;
    s16 pad6;
    s16 tx;
    s16 ty;
    s16 tz;
    s16 padE;
    s16 px;
    s16 py;
    s16 pz;
} Cam;

typedef struct Ent {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x71 - 0x30];
    u8 unk71;
} Ent;

typedef struct Ent2 {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x80 - 0x30];
    u8 state;
} Ent2;

typedef struct St {
    u8 pad0[3];
    u8 unk3;
    s16 unk4;
} St;

extern Player D_800EC2A0_player;
extern Ent D_80143D70_bossActors;
extern Ent2 D_80144598_bomb;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern St D_80143EF8_bossCtl;

extern void Camera_FollowStep_80049614(void *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void func_8004AF98(void *);
extern void Camera_EaseAt_80047578(void *, s32, s32, s32);
extern void Camera_EaseEye_80047484(void *, s32, s32, s32);
extern void Camera_AddShift_80047740(s32, s32, s32);

void TVTower_Boss_Camera_801402D8(void *arg0) {
    SVECTOR v;
    Cam *e = (Cam *)0x1F800000;
    Ent *o = &D_80143D70_bossActors;
    Ent2 *p;
    St *st;
    u8 k;

    if (D_800EC2A0_player.posZ < -0xA5A) {
        Camera_FollowStep_80049614(arg0, 0);
        return;
    }
    e->px = D_800EC2A0_player.posX;
    e->py = D_800EC2A0_player.posY - 0x80;
    e->pz = D_800EC2A0_player.posZ;
    e->tx = (o->x + e->px * 3) / 4;
    e->ty = -0x1200;
    e->tz = (o->z + e->pz * 3) / 4;
    v.vx = e->tx - e->px;
    v.vy = 0;
    v.vz = e->tz - e->pz;
    func_80030200(&v, &v);
    e->cx = e->px - v.vx / 4 * 3;
    e->cy = o->y - 0x3E8;
    e->cz = e->pz - v.vz / 4 * 3;
    k = o->unk71;
    if (k < 4) {
        e->cx = e->px - v.vx / 2;
        e->cy = o->y - 0x76C;
        e->cz = e->pz - (s16)(v.vz / 2 + 0x200);
    } else if (k == 13 || k == 14) {
        v.vx = -e->px;
        v.vy = 0;
        v.vz = 0x400 - e->pz;
        func_80030200(&v, &v);
        e->tx = e->px + (v.vx >> 1);
        e->ty = e->py - 0xC8;
        e->tz = e->pz + (v.vz >> 1);
        e->cx = e->px - (v.vx >> 1);
        e->cy = e->py - 0x118;
        e->cz = e->pz - (v.vz >> 1);
    } else if (k == 10 || k == 11 || k == 12 || k == 15 || k == 16 || k == 21) {
        e->ty = o->y + 0x640;
        e->cy = e->py;
        e->cx = e->px - v.vx / 3;
        e->cz = e->pz - v.vz / 3;
    } else if (k == 20 || k == 22) {
        e->cx = e->px + v.vz / 2;
        e->cz = e->pz - v.vx / 2;
        e->ty = o->y;
        e->cy = e->py - 0x17C;
    }
    p = &D_80144598_bomb;
    if (p->state != 0) {
        v.vy = 0;
        v.vx = p->x - e->px;
        v.vz = p->z - e->pz;
        func_80030200(&v, &v);
        e->tx = p->x;
        e->ty = e->py - 0xC8;
        e->tz = p->z;
        e->cx = e->px - (v.vx >> 1);
        e->cy = e->py - 0x400;
        e->cz = e->pz - (v.vz >> 1);
    }
    if (e->ty > -0x1200) {
        e->ty = -0x1200;
    }
    if (D_800EC392_heldGadget == 3 && D_800E69D6_camSlingshotAim != 1) {
        func_8004AF98(arg0);
    }
    Camera_EaseAt_80047578(arg0, 0x20, 0x18, 0x20);
    Camera_EaseEye_80047484(arg0, 0x18, 0x18, 0x18);
    st = &D_80143EF8_bossCtl;
    if (st->unk3 != 0) {
        Camera_AddShift_80047740(0, 0, st->unk4);
        st->unk4 += 0x18;
        if (--st->unk3 == 0) {
            st->unk4 = 0;
        }
    }
}
