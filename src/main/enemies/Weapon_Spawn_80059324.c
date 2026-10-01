#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x8];
    s32 unk8;
    u8 padC[0x22 - 0xC];
    u8 unk22;
    u8 pad23[0x2A - 0x23];
    s16 unk2A;
} Fx;

typedef struct {
    s32 unk0;
    s32 unk4;
    Fx *unk8;
    u8 type;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 pad14[2];
    u8 unk16;
    u8 unk17;
    u16 unk18;
    u16 unk1A;
    s16 x;
    s16 y;
    s16 z;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    u8 pad2C[2];
    s16 unk2E;
} Elem;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 unk9;
    u8 padA[2];
} Tbl;

extern Elem D_800B8DF0_weapons[];
extern Player D_800EC2A0_player;
extern Tbl D_800AF8E0_missileLaunchProfiles[];

extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, Tbl *, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void *func_800A3820(void *, s32, s32);
extern Fx *Projectile_Alloc_80084B98(void);
extern void Projectile_SetLife_80084C88(Fx *, s32);
extern void Projectile_Set_80084C18(Fx *, s16 *, SVECTOR *, s32);
extern void Projectile_SetTrail_80084C44(Fx *, s32);
extern void Projectile_SetHitEffect_80084D48(Fx *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, s16 *);

s32 Weapon_Spawn_80059324(SVECTOR *pos, s32 arg1, s32 type, s32 param) {
    SVECTOR v;
    MATRIX m;
    SVECTOR t;
    SVECTOR u;
    Elem *e;
    Tbl *tb;
    s32 i;
    s32 n;
    s32 floor;
    s32 k;
    s16 c;
    u8 k8;
    s16 t16;

    if (type == 6) {
        n = 0;
        i = 15;
        e = D_800B8DF0_weapons;
        for (; i >= 0; i--, e++) {
            if (e->type == 6) {
                n++;
            }
        }
        if (n >= 4) {
            return 1;
        }
    }
    floor = Ground_GetHeight_80043420(pos->vx, pos->vy, pos->vz);
    i = 15;
    e = D_800B8DF0_weapons;
    for (; i >= 0; i--, e++) {
        if (e->type != 0) {
            continue;
        }
        e->unk2E = 0;
        e->unk0 = 0;
        e->unk4 = arg1;
        e->x = pos->vx;
        e->y = pos->vy;
        e->z = pos->vz;
        e->unk12 = 1;
        e->unkD = 0;
        e->unk2A = floor;
        e->unk11 = 0;
        e->unk13 = 0;
        e->unk22 = 0;
        e->unkE = 0;
        e->unkF = 0;
        switch (type) {
        case 6:
            k8 = param;
            if (k8 >= 5) {
                k8 = 0;
            }
            v.vx = D_800EC2A0_player.posX - pos->vx;
            v.vy = 0;
            v.vz = D_800EC2A0_player.posZ - pos->vz;
            tb = &D_800AF8E0_missileLaunchProfiles[k8];
            func_80030200(&v, &v);
            Matrix_FromDirXZ_80014824(&v, &m);
            func_800300D0(&m, tb, &v);
            e->unk24 = v.vx;
            e->unk26 = v.vy;
            e->unk28 = v.vz;
            e->unkE = tb->unk8;
            e->unkD = tb->unk9;
            e->unk10 = 1;
            Sound_PlaySE_800878D0(0x4C);
            break;
        case 7:
            e->unk10 = 3;
            t16 = (D_800EC2A0_player.posY - pos->vy) / 3;
            if (t16 < -0x400) {
                c = -0x400;
            } else if (t16 > 0x400) {
                c = 0x400;
            } else {
                c = t16;
            }
            t.vx = D_800EC2A0_player.posX + D_800EC2A0_player.moveX * 16 - pos->vx;
            t.vy = 0;
            t.vz = D_800EC2A0_player.posZ + D_800EC2A0_player.moveZ * 16 - pos->vz;
            t.vx = t.vx * (0x400 - c) >> 10;
            t.vz = t.vz * (0x400 - c) >> 10;
            e->unk24 = t.vx / 24;
            e->unk28 = t.vz / 24;
            e->unk26 = -0x30;
            break;
        case 8:
            e->unk10 = 4;
            func_800A3820(&u, 0, 8);
            u.vx = D_800EC2A0_player.posX - pos->vx;
            u.vz = D_800EC2A0_player.posZ - pos->vz;
            t = u;
            e->unk24 = t.vx / 128;
            e->unk28 = t.vz / 128;
            e->unk26 = -6;
            break;
        case 9:
            e->unk10 = 4;
            func_800A3820(&u, 0, 8);
            u.vx = D_800EC2A0_player.posX - pos->vx;
            u.vz = D_800EC2A0_player.posZ - pos->vz;
            t = u;
            e->unk24 = t.vx / 32;
            e->unk28 = t.vz / 32;
            e->unk26 = -0xF;
            break;
        case 5:
            e->unk26 = -0x14;
            e->unk1A = 0x5B;
            e->unk18 = 0x7CAD;
            e->unk12 = 3;
            e->unk24 = 0;
            e->unk28 = 0;
            e->unk16 = 0x1F;
            e->unk17 = 0x1F;
            break;
        case 1:
            t.vx = ((SVECTOR *)param)->vx;
            t.vy = ((SVECTOR *)param)->vy;
            t.vz = ((SVECTOR *)param)->vz;
            if ((e->unk8 = Projectile_Alloc_80084B98()) == 0) {
                return 1;
            }
            Projectile_SetLife_80084C88(e->unk8, 0x38);
            Projectile_Set_80084C18(e->unk8, &e->x, &t, 0);
            Projectile_SetTrail_80084C44(e->unk8, 1);
            Projectile_SetHitEffect_80084D48(e->unk8, 0x10A, 0x6B, 0x59);
            e->unk8->unk8 = e->unk4;
            Effect_Spawn_80069918(0x10B, &e->x);
            break;
        case 10:
            e->unk10 = 0xC;
            func_800A3820(&u, 0, 8);
            u.vx = D_800EC2A0_player.posX - e->x;
            u.vz = D_800EC2A0_player.posZ - e->z;
            t = u;
            func_80030200(&t, &t);
            switch (param) {
            case 0:
            default:
                t.vx /= 128;
                t.vz /= 128;
                k = 0x21;
                t.vy = 0x2E;
                break;
            case 1:
                t.vx /= 128;
                t.vz /= 128;
                k = 0x41;
                t.vy = 0x2E;
                break;
            }
            e->unk24 = t.vx;
            e->unk26 = t.vy;
            e->unk28 = t.vz;
            if ((e->unk8 = Projectile_Alloc_80084B98()) == 0) {
                return 1;
            }
            Projectile_Set_80084C18(e->unk8, &e->x, &t, k);
            e->unk8->unk8 = e->unk4;
            e->unk8->unk22 = 8;
            e->unk8->unk2A = 0xC01;
            break;
        case 2:
            u.vx = ((SVECTOR *)param)->vx;
            u.vy = ((SVECTOR *)param)->vy;
            u.vz = ((SVECTOR *)param)->vz;
            if ((e->unk8 = Projectile_Alloc_80084B98()) == 0) {
                return 1;
            }
            Projectile_Set_80084C18(e->unk8, &e->x, &u, 0);
            Projectile_SetTrail_80084C44(e->unk8, 2);
            Projectile_SetHitEffect_80084D48(e->unk8, 0x112, 0x5A, 0xFF);
            e->unk8->unk8 = e->unk4;
            Effect_Spawn_80069918(0x118, &e->x);
            break;
        case 3:
        case 4:
            e->unk24 = 0;
            e->unk26 = 0;
            e->unk28 = 0;
            break;
        }
        e->type = type;
        return 0;
    }
    return 1;
}
