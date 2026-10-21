#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x8];
    s32 owner;                          // Projectile owner, passed to Collision_Set as the shape's owner
    u8 padC[0x22 - 0xC];
    u8 gravity;                         // added to the projectile's y velocity each frame (motion mode 1)
    u8 pad23[0x2A - 0x23];
    s16 unk2A;                          // Projectiles_Move_80084D64 copies it to the type-7 shape's +0x24 (CollisionShape.attack) each frame; 0xC01 here
} Projectile;

typedef struct {
    s32 shape;                          // hit shape from EnemyShot_AddHitSphere (CollisionShape *), 0 at spawn
    s32 owner;                          // owning object (EnemyShot_Spawn arg1), passed to Collision_Set
    Projectile *projectile;             // the projectile of kinds 1, 2 and 10 (Projectile_Alloc_80084B98)
    u8 type;
    u8 steerDelay;                      // missile: frames before it starts homing on Spike (effect 0x10B when it reaches 0)
    u8 startDelay;                      // frames the shot stays hidden and still before it moves
    u8 nearSpike;                       // missile: 1 once within ~0xC4 of Spike; then it stops homing and drops (vy += 2)
    u8 model;                           // D_800F4CF0_itemModels index drawn for kinds 6 and up
    u8 frame;                           // banana: texture frame (u = frame * 32)
    u8 frameTimer;                      // banana: frames until the next texture frame (reload 2)
    u8 hide;                            // nonzero: not drawn this frame (start delay, banana flicker)
    u8 pad14[2];
    u8 w;                               // FT4 sprite width in texels (banana 0x1F)
    u8 h;                               // FT4 sprite height in texels (banana 0x1F)
    u16 clut;                           // FT4 clut word (banana 0x7CAD)
    u16 tpage;                          // FT4 tpage word (banana 0x5B)
    s16 x;
    s16 y;
    s16 z;
    s16 unk22;
    s16 vx;                             // velocity, added to the position each frame by kinds 5-9 (kind 5 only while airborne)
    s16 vy;                             // velocity, added to the position each frame by kinds 5-9 (kind 5 only while airborne)
    s16 vz;                             // velocity, added to the position each frame by kinds 5-9 (kind 5 only while airborne)
    s16 ground;                         // ground height under the shot (Ground_GetHeight_80043420)
    u8 pad2C[2];
    s16 timer;                          // frame counter, cleared at spawn (kind 5, the banana, jumps it to 0x3C when it pops up; kinds 7-9 to 0x400 on the first bounce)
} Elem;

typedef struct {
    u8 pad0[8];
    u8 startDelay;                      // copied to the missile's startDelay
    u8 steerDelay;                      // copied to the missile's steerDelay
    u8 padA[2];
} Tbl;

extern Elem D_800B8DF0_enemyShots[];
extern Player D_800EC2A0_player;
extern Tbl D_800AF8E0_missileLaunchProfiles[];

extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, Tbl *, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void *memset(void *, s32, s32);
extern Projectile *Projectile_Alloc_80084B98(void);
extern void Projectile_SetLife_80084C88(Projectile *, s32);
extern void Projectile_Set_80084C18(Projectile *, s16 *, SVECTOR *, s32);
extern void Projectile_SetTrail_80084C44(Projectile *, s32);
extern void Projectile_SetHitEffect_80084D48(Projectile *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, s16 *);

s32 EnemyShot_Spawn_80059324(SVECTOR *pos, s32 owner, s32 type, s32 param) {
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
        e = D_800B8DF0_enemyShots;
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
    e = D_800B8DF0_enemyShots;
    for (; i >= 0; i--, e++) {
        if (e->type != 0) {
            continue;
        }

        e->timer = 0;
        e->shape = 0;
        e->owner = owner;
        e->x = pos->vx;
        e->y = pos->vy;
        e->z = pos->vz;
        e->frameTimer = 1;
        e->steerDelay = 0;
        e->ground = floor;
        e->frame = 0;
        e->hide = 0;
        e->unk22 = 0;
        e->startDelay = 0;
        e->nearSpike = 0;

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
            VectorNormalSS(&v, &v);
            Matrix_FromDirXZ_80014824(&v, &m);
            ApplyMatrixSV(&m, tb, &v);
            e->vx = v.vx;
            e->vy = v.vy;
            e->vz = v.vz;
            e->startDelay = tb->startDelay;
            e->steerDelay = tb->steerDelay;
            e->model = 1;
            Sound_PlaySE_800878D0(0x4C);
            break;
        case 7:
            e->model = 3;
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
            e->vx = t.vx / 24;
            e->vz = t.vz / 24;
            e->vy = -0x30;
            break;
        case 8:
            e->model = 4;
            memset(&u, 0, 8);
            u.vx = D_800EC2A0_player.posX - pos->vx;
            u.vz = D_800EC2A0_player.posZ - pos->vz;
            t = u;
            e->vx = t.vx / 128;
            e->vz = t.vz / 128;
            e->vy = -6;
            break;
        case 9:
            e->model = 4;
            memset(&u, 0, 8);
            u.vx = D_800EC2A0_player.posX - pos->vx;
            u.vz = D_800EC2A0_player.posZ - pos->vz;
            t = u;
            e->vx = t.vx / 32;
            e->vz = t.vz / 32;
            e->vy = -0xF;
            break;
        case 5:
            e->vy = -0x14;
            e->tpage = 0x5B;
            e->clut = 0x7CAD;
            e->frameTimer = 3;
            e->vx = 0;
            e->vz = 0;
            e->w = 0x1F;
            e->h = 0x1F;
            break;
        case 1:
            t.vx = ((SVECTOR *)param)->vx;
            t.vy = ((SVECTOR *)param)->vy;
            t.vz = ((SVECTOR *)param)->vz;

            if ((e->projectile = Projectile_Alloc_80084B98()) == 0) {
                return 1;
            }

            Projectile_SetLife_80084C88(e->projectile, 0x38);
            Projectile_Set_80084C18(e->projectile, &e->x, &t, 0);
            Projectile_SetTrail_80084C44(e->projectile, 1);
            Projectile_SetHitEffect_80084D48(e->projectile, 0x10A, 0x6B, 0x59);
            e->projectile->owner = e->owner;
            Effect_Spawn_80069918(0x10B, &e->x);
            break;
        case 10:
            e->model = 0xC;
            memset(&u, 0, 8);
            u.vx = D_800EC2A0_player.posX - e->x;
            u.vz = D_800EC2A0_player.posZ - e->z;
            t = u;
            VectorNormalSS(&t, &t);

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

            e->vx = t.vx;
            e->vy = t.vy;
            e->vz = t.vz;

            if ((e->projectile = Projectile_Alloc_80084B98()) == 0) {
                return 1;
            }

            Projectile_Set_80084C18(e->projectile, &e->x, &t, k);
            e->projectile->owner = e->owner;
            e->projectile->gravity = 8;
            e->projectile->unk2A = 0xC01;
            break;
        case 2:
            u.vx = ((SVECTOR *)param)->vx;
            u.vy = ((SVECTOR *)param)->vy;
            u.vz = ((SVECTOR *)param)->vz;

            if ((e->projectile = Projectile_Alloc_80084B98()) == 0) {
                return 1;
            }

            Projectile_Set_80084C18(e->projectile, &e->x, &u, 0);
            Projectile_SetTrail_80084C44(e->projectile, 2);
            Projectile_SetHitEffect_80084D48(e->projectile, 0x112, 0x5A, 0xFF);
            e->projectile->owner = e->owner;
            Effect_Spawn_80069918(0x118, &e->x);
            break;
        case 3:
        case 4:
            e->vx = 0;
            e->vy = 0;
            e->vz = 0;
            break;
        }

        e->type = type;
        return 0;
    }

    return 1;
}
