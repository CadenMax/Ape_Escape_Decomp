#include "ctx.h"
#include "game.h"
#include "player.h"

typedef struct {
    u8 state;                           // 0x00 projectile state: 0 free, 3 flying, 1 ended by Projectile_End, 2 timed out (life 0); 1 and 2 are freed the next frame
    u8 pad1[0x1C - 1];
    s16 velX;                           // 0x1C projectile velocity x
    s16 velY;                           // 0x1E projectile velocity y
    s16 velZ;                           // 0x20 projectile velocity z
} Obj;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Pos;

typedef struct {
    s32 x;                              // 0x00 shape position x
    s32 y;                              // 0x04 shape position y
    s32 z;                              // 0x08 shape position z
    u8 padC[0x20-0xC];
    s16 radius;                         // 0x20 shape radius
    s16 pad22;
    s16 unk24;
    s16 flags;                          // 0x26 shape flags (CollisionShape.flags)
} Eff;

typedef struct {
    Eff *shape;                         // 0x00 collision shape of the kind-6 blast
    Obj *proj;                          // 0x04 its projectile (D_800F5440_projectiles slot)
    Pos *target;                        // 0x08 lock-on target (SlingLockOn.target), 0 = none
    s16 posX;                           // 0x0C shot position x (PlayerShot_Spawn's pos)
    s16 posY;                           // 0x0E shot position y
    s16 posZ;                           // 0x10 shot position z
    u8 kind;                            // 0x12 shot kind (SHOT_*, include/gadget.h), 7 = spent pellet falling, 0 = free
    u8 timer;                           // 0x13 frame counter of kinds 6 and 7
    s16 velX;                           // 0x14 spent pellet velocity x
    s16 velY;                           // 0x16 velocity y (+0xC gravity per frame)
    s16 velZ;                           // 0x18 velocity z
    u8 pad1A[2];
} PlayerShot;

typedef struct {
    s8 unk0[16504];
} DrawBuf;

typedef struct {
    s32 unk0[4];
} Model;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern PlayerShot D_800BF3C0_playerShots[];
extern u8 D_800B2A2C_playerShotModels[];
extern Model D_800F4CF0_itemModels[];
extern s32 D_800E7DC0_projVerts[];
extern u16 D_800AE9D0_rand1;
extern MATRIX D_800E7980_viewMatrix;
extern DrawBuf D_800EC490_gameDbOt[];

extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixZ(s32, MATRIX *);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void PlayerShot_Fire_80085700(s16 *, s16 *, s32);
extern void func_8014263C(s16 *, SVECTOR *);
extern void func_8014022C(s16 *, SVECTOR *);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, Player *);
extern void Matrix_FromDir_8001486C(s16 *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(Model *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(DrawBuf *, s32 *, Model *);

void PlayerShots_Update_800857CC(void) {
    MATRIX m;
    MATRIX m2;
    SVECTOR v;
    PlayerShot *e;
    s32 i;
    s32 y;
    s16 t;
    Eff *p;
    u16 k;

    Matrix_Identity_8004639C(&m2);
    RotMatrixZ((D_800EC410_game.frame & 0xF) << 8, &m2);
    e = D_800BF3C0_playerShots;
    for (i = 3; i >= 0; i--, e++) {
        if (e->kind == 0) {
            continue;
        }

        if ((u8)(e->proj->state - 1) < 2) {
            switch (e->kind) {
            case 5:
                e->kind = 0;
                Effect_Spawn_80069918(0x10D, &e->posX);
                v.vx = D_800EC2A0_player.posX - e->posX;
                v.vy = 0;
                v.vz = D_800EC2A0_player.posZ - e->posZ;
                k = D_800EC410_game.room;
                if (k == 0x42) {
                    func_8014263C(&e->posX, &v);
                } else if (k == 0x38) {
                    func_8014022C(&e->posX, &v);
                }
                break;
            case 2:
                Effect_Spawn_80069918(0x102, &e->posX);
                e->velZ = 0;
                e->velY = 0;
                e->velX = 0;
                PlayerShot_Fire_80085700(&e->posX, &e->velX, 6);
                Effect_Spawn_80069918(0x113, &e->posX);
                e->kind = 0;
                break;
            default:
                e->kind = 0;
                break;
            case 1:
                if (e->proj->state == 2) {
                    e->kind = 0;
                    break;
                }

                e->kind = 7;
                e->timer = 0;
                e->velX = -e->proj->velX / 8;
                e->velZ = -e->proj->velZ / 8;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                e->velY = -((D_800AE9D0_rand1 >> 8) & 0x3F);
                break;
            }

            continue;
        }

        switch (e->kind) {
        case 7:
            e->posX += e->velX;
            e->posY += e->velY;
            e->posZ += e->velZ;
            e->timer++;
            e->velY += 0xC;
            y = Ground_GetHeight_80043420(e->posX, e->posY, e->posZ) - 0x20;
            if (e->posY >= (s16)y) {
                e->posY = y;
                e->velX /= 2;
                t = -e->velY / 3;
                e->velY = t;
                e->velZ /= 2;

                if (t >= -0x13) {
                    e->kind = 0;
                } else {
                    Effect_Spawn_80069918(4, &e->posX);
                }
            }

            if (e->timer >= 0x3C) {
                e->kind = 0;
            }
            break;
        case 5:
            Effect_Spawn_80069918(4, &e->posX);
            e->proj->velY += 4;
            break;
        case 3:
            if (e->target != 0) {
                e->proj->velX = e->proj->velX * 925 >> 10;
                e->proj->velY = e->proj->velY * 925 >> 10;
                e->proj->velZ = e->proj->velZ * 925 >> 10;
                v.vx = e->target->x - e->posX;
                v.vy = e->target->y - (s16)(e->posY + 0x40);
                v.vz = e->target->z - e->posZ;
                VectorNormalSS(&v, &v);
                e->proj->velX += v.vx >> 8;
                e->proj->velY += v.vy >> 8;
                e->proj->velZ += v.vz >> 8;
                e->proj->velX = e->proj->velX < -0x60 ? -0x60 : (e->proj->velX > 0x60 ? 0x60 : e->proj->velX);
                e->proj->velY = e->proj->velY < -0x60 ? -0x60 : (e->proj->velY > 0x60 ? 0x60 : e->proj->velY);
                e->proj->velZ = e->proj->velZ < -0x60 ? -0x60 : (e->proj->velZ > 0x60 ? 0x60 : e->proj->velZ);
            }
            break;
        case 6:
            if (++e->timer >= 10) {
                e->kind = 0;
                break;
            }

            e->shape = p = Collision_AllocShape_80072280();
            if (p != 0) {
                p->x = e->posX;
                e->shape->y = e->posY;
                e->shape->z = e->posZ;
                e->shape->radius = e->timer * 48;
                e->shape->unk24 = 0xE36;
                e->shape->flags = 0x203;
                Collision_Set_80071EA4(0x11, e->shape, &D_800EC2A0_player);
            }
            break;
        }

        if (e->kind != 6) {
            Matrix_FromDir_8001486C(&e->proj->velX, &m);
            m.t[0] = e->posX;
            m.t[1] = e->posY;
            m.t[2] = e->posZ;
            CompMatrix(&m, &m2, &m);
            CompMatrix(&D_800E7980_viewMatrix, &m, &m);
            { Model *mp; s32 k; k = D_800B2A2C_playerShotModels[e->kind]; mp = D_800F4CF0_itemModels; Model_ProjectRigid_800161E0(&mp[k], &m, D_800E7DC0_projVerts); }
            { Model_Draw_80017CF4((DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_800F4CF0_itemModels[D_800B2A2C_playerShotModels[e->kind]]); }
        }
    }
}
