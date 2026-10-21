#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frame counter of states 1-3
    s16 triggerDist;                    // z distance from the model within which Spike (x < -0x200) starts the swing
    s16 padA;
    s16 model;                          // D_800B4E24_roomModels index of the swinging model; < 0 = no attack shape (and Init puts the entry in state 4)
    s16 restAngle;                      // Z angle in degrees at rest (state 0)
    s16 swingAngle;                     // Z angle in degrees held in state 2
    s16 swingFrames;                    // frames of the swing out (state 1) and back (state 3)
    s16 holdFrames;                     // frames held at swingAngle (state 2)
} Door;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 pad22;
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern Player D_800EC2A0_player;

extern void Sound_PlaySE_800878D0(s32);
extern s32 rsin(s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);

// A model that swings about Z (SE 0x1A, then 0x60 at full swing) when Spike is within triggerDist of it in z and at x < -0x200; while he is under it, it places a kind-6
// attack shape (unk24 = 1, radius 0x100) 0x80 beside him in Z each frame.
s32 Mechanism_SwingHitUpdate_801420E8(Door *o) {
    SVECTOR rot;
    SVECTOR out;
    MATRIX m;
    s32 a;
    s32 s;
    s32 base;
    s32 h;
    s32 off;
    Eff *e;

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;

    switch (o->state) {
    case 0:
        if (ABS(D_800EC2CC_playerPosZ - D_800B4E24_roomModels[o->model].posZ) < o->triggerDist && D_800EC2C4_playerPosX < -0x200) {
            o->state = 1;
            o->timer = 0;
            Sound_PlaySE_800878D0(0x1A);
        }

        rot.vy = 0;
        rot.vx = 0;
        a = ((-o->restAngle) << 12) / 360;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 1:
        if (++o->timer > o->swingFrames) {
            a = ((-o->swingAngle) << 12) / 360;
            o->timer = 0;
            o->state = 2;
            Sound_PlaySE_800878D0(0x60);
        } else {
            s = rsin((o->timer << 10) / o->swingFrames);
            a = ((-o->restAngle) << 12) / 360 + (ABS(o->swingAngle - o->restAngle) * s) / 360;
        }

        rot.vy = 0;
        rot.vx = 0;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 2:
        if (++o->timer > o->holdFrames) {
            o->state = 3;
            o->timer = o->swingFrames;
        }

        rot.vy = 0;
        rot.vx = 0;
        a = ((-o->swingAngle) << 12) / 360;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 3:
        if (--o->timer <= 0) {
            a = ((-o->restAngle) << 12) / 360;
            o->state = 0;
            o->timer = 0;
        } else {
            base = ((-o->restAngle) << 12) / 360;
            a = base + (((ABS(o->swingAngle - o->restAngle) * o->timer) / o->swingFrames) << 12) / 360;
        }

        rot.vy = 0;
        rot.vx = 0;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 4:
        break;
    }

    if (o->model < 0) {
        return 0;
    }

    rot.vy = 0;
    rot.vx = 0;
    rot.vz = a;
    RotMatrixZYX(&rot, &m);
    rot.vx = 0;
    rot.vy = 0x980;
    rot.vz = 0;
    ApplyMatrixSV(&m, &rot, &out);

    if (ABS(D_800EC2CC_playerPosZ - D_800B4E24_roomModels[o->model].posZ) < 0x80) {
        if (ABS(D_800EC2C4_playerPosX - D_800B4E24_roomModels[o->model].posX) < abs(out.vx)) {
            h = D_800B4E24_roomModels[o->model].posY - (out.vy * ABS(D_800EC2C4_playerPosX - D_800B4E24_roomModels[o->model].posX)) / abs(out.vx);
            if (D_800EC2A0_player.posY < h) {
                return 0;
            }

            if (D_800EC2A0_player.posY - D_800EC2A0_player.height > h + 0x200) {
                return 0;
            }

            rot.vy = 0;
            rot.vx = 0;

            if (D_800B4E24_roomModels[o->model].posZ < D_800EC2A0_player.posZ) {
                rot.vz = 0x1000;
                off = -0x80;
            } else {
                rot.vz = -0x1000;
                off = 0x80;
            }

            e = Collision_AllocShape_80072280();
            if (e != 0) {
                e->rot = rot;
                e->x = D_800EC2A0_player.posX;
                e->y = D_800EC2A0_player.posY;
                e->z = D_800EC2A0_player.posZ + off;
                e->radius = 0x100;
                e->unk24 = 1;
                e->flags = 0x202;
                Collision_Set_80071EA4(6, e, 0);
            }
        }
    }

    return 0;
}
