#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct { s16 x, y, z; } Vec3s;

typedef struct {
    /* 0x00 */ MATRIX mtx;
    /* 0x20 */ SVECTOR rot;
    /* 0x28 */ SVECTOR rotVel;
    /* 0x30 */ Vec3s pos;
    /* 0x36 */ Vec3s vel;
    /* 0x3C */ s8 state;
    /* 0x3D */ u8 timer;
    /* 0x3E */ s16 groundY;
    /* 0x40 */ s16 index;
} Debris;

typedef struct { u8 d[0x4078]; } ObjBig;

extern Debris D_800BB9E0_debris[12];
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800E7DC0_projVerts;
extern MATRIX D_800E7980_viewMatrix;
extern Game D_800EC410_game;

extern void func_8002FCE0(SVECTOR *rot, MATRIX *m);
extern void func_80031850(MATRIX *a, MATRIX *b, MATRIX *out);
extern void func_8002FF70(MATRIX *a, MATRIX *b, MATRIX *out);
extern void RoomModel_Project_8001610C(RoomModel *a, MATRIX *b, MATRIX *c);
extern void Model_DrawFlags0_80017E7C(ObjBig *a, MATRIX *b, RoomModel *c);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Effect_UpdateDebris_800713D0(void) {
    MATRIX m;
    Debris *d;
    s32 i;
    s16 vy;

    for (i = 11, d = D_800BB9E0_debris; i >= 0; i--, d++) {
        if (d->state == 0) {
            continue;
        }
        d->timer++;
        if (d->state < 2 && (d->timer & 1)) {
            continue;
        }

        func_8002FCE0(&d->rot, &m);
        m.t[0] = d->pos.x;
        m.t[1] = d->pos.y;
        m.t[2] = d->pos.z;
        func_80031850(&m, &d->mtx, &m);
        func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
        RoomModel_Project_8001610C(&D_800B4E24_roomModels[d->index], &m, &D_800E7DC0_projVerts);
        Model_DrawFlags0_80017E7C((ObjBig *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, &D_800B4E24_roomModels[d->index]);

        d->rot.vx += d->rotVel.vx;
        d->rot.vy += d->rotVel.vy;
        d->rot.vz += d->rotVel.vz;
        d->pos.x += d->vel.x;
        d->pos.y += d->vel.y;
        vy = d->vel.y + 10;
        d->vel.y = vy;
        d->pos.z += d->vel.z;
        if (vy >= 0 && d->pos.y > d->groundY) {
            d->pos.y = d->groundY;
            Effect_Spawn_80069918(5, &d->pos);
            d->state--;
            if (d->state != 0) {
                d->vel.y = -d->vel.y / 3;
            }
        }
    }
}
