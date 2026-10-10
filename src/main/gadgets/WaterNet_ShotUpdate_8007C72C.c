#include "ctx.h"
#include "game.h"
#include "player.h"

typedef struct Unk8005815CSub {
    s32 x;                              // CollisionShape.x (position)
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX (velocity)
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    SVECTOR unk18;                      // set to the shot's dir here; include/collision.h keeps it as pad18
    s16 radius;                         // CollisionShape.radius (radius)
    s16 height;                         // CollisionShape.height (height)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (collision flags)
} Unk8005815CSub;

extern SwimState D_800F5290_swim;
extern s32 D_800F52A0_swimShotTimer;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern s32 D_800EC1F0_waterNetShotModel[];
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void *D_800EC418_gameOt;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixX(s32, MATRIX *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(void *, void *, void *);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Model_Draw_80017CF4(void *, void *, void *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Effect_Spawn_80069918(s32, void *);

// Water Net shot, once per frame (timer = swim.shotTimer, 1 at the start): grows and draws
// D_800EC1F0_waterNetShotModel (fading after timer 10, blinking from 0x10). While timer < 0x10 (at most 15
// frames) it moves by dir >> 6; it stops once it leaves the water (area kind 1) or goes below the ground,
// otherwise it registers a type-8 (capture) collision shape of radius shotTimer << 4 (with cookies, and
// inputLock != 0xB). Effects 0x14/0x12/0x15 spawn at it while it moves; the timer is cleared after 0x15.
void WaterNet_ShotUpdate_8007C72C(void) {
    MATRIX mtx;
    MATRIX rotMtx;
    VECTOR scale;
    Unk8005815CSub *shape;
    s32 timer;
    s32 col;
    s32 x;
    s32 y;
    s32 z;
    s32 temp;

    timer = D_800F5290_swim.shotTimer;
    temp = D_800F5290_swim.scale + 0x400;
    scale.vx = temp;
    scale.vy = temp;
    scale.vz = temp;
    D_800F5290_swim.scale = temp;

    Matrix_Identity_8004639C(&rotMtx);
    RotMatrixX(0x400, &rotMtx);
    Matrix_FromDir_8001486C(&D_800F5290_swim.dir, &mtx);
    ScaleMatrix(&mtx, &scale);
    MulMatrix0(&mtx, &rotMtx, &mtx);
    mtx.t[0] = D_800F5290_swim.x;
    mtx.t[1] = D_800F5290_swim.y;
    mtx.t[2] = D_800F5290_swim.z;
    CompMatrix(&D_800E7980_viewMatrix, &mtx, &mtx);
    Model_ProjectRigid_800161E0(D_800EC1F0_waterNetShotModel, &mtx, D_800E7DC0_projVerts);

    col = 0xFF;
    if (timer - 10 > 0) {
        col = 0xFF - ((timer - 10) * 51);
        if (col < 0) {
            col = 0;
        }
    }
    col <<= 4;
    Light_SetMode_80015D78(2, col, col, col);

    if (timer < 0x10 || (timer & 1)) {
        Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, D_800EC1F0_waterNetShotModel);
    }
    Light_SetMode_80015D78(3, 0, 0, 0);

    if (timer < 0x10) {
        x = D_800F5290_swim.x + (D_800F5290_swim.dir.vx >> 6);
        y = D_800F5290_swim.y + (D_800F5290_swim.dir.vy >> 6);
        D_800F5290_swim.x = x;
        D_800F5290_swim.y = y;
        z = D_800F5290_swim.z + (D_800F5290_swim.dir.vz >> 6);
        D_800F5290_swim.z = z;
        if (((Room_AreaAt_80079858(x, y + 0x20, z) & 0xFFFF) >> 12) != 1) {
            timer = 0x10;
        } else if (Ground_GetHeight_80043420(x, y, z) < y) {
            timer = 0x10;
        } else if (D_800EC410_game.inputLock != 0xB) {
            if (D_800EC2A0_player.cookies > 0) {
                shape = Collision_AllocShape_80072280();
                if (shape != 0) {
                    shape->unk18 = D_800F5290_swim.dir;
                    shape->x = D_800F5290_swim.x;
                    shape->y = D_800F5290_swim.y;
                    shape->z = D_800F5290_swim.z;
                    shape->radius = (u16)D_800F5290_swim.shotTimer << 4;
                    Collision_Set_80071EA4(8, shape, &D_800EC2A0_player);
                    shape->unk24 = 0x100;
                    shape->flags = 0;
                }
            }
        }
    }

    if (timer++ >= 0x15) {
        D_800F52A0_swimShotTimer = 0;
    } else {
        D_800F52A0_swimShotTimer = timer;
    }
    if (timer < 0x10) {
        Effect_Spawn_80069918(0x14, &D_800F5290_swim);
        Effect_Spawn_80069918(0x12, &D_800F5290_swim);
        Effect_Spawn_80069918(0x15, &D_800F5290_swim);
    }
}
