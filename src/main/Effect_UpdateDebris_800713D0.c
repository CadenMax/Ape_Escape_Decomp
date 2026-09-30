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
extern void func_80017E7C(ObjBig *a, MATRIX *b, RoomModel *c);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Effect_UpdateDebris_800713D0(void) {
    MATRIX sp10;
    Debris *p;
    s32 i;
    s16 vy;

    for (i = 11, p = D_800BB9E0_debris; i >= 0; i--, p++) {
        if (p->state == 0) {
            continue;
        }
        p->timer++;
        if (p->state < 2 && (p->timer & 1)) {
            continue;
        }

        func_8002FCE0(&p->rot, &sp10);
        sp10.t[0] = p->pos.x;
        sp10.t[1] = p->pos.y;
        sp10.t[2] = p->pos.z;
        func_80031850(&sp10, &p->mtx, &sp10);
        func_8002FF70(&D_800E7980_viewMatrix, &sp10, &sp10);
        RoomModel_Project_8001610C(&D_800B4E24_roomModels[p->index], &sp10, &D_800E7DC0_projVerts);
        func_80017E7C((ObjBig *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, &D_800B4E24_roomModels[p->index]);

        p->rot.vx += p->rotVel.vx;
        p->rot.vy += p->rotVel.vy;
        p->rot.vz += p->rotVel.vz;
        p->pos.x += p->vel.x;
        p->pos.y += p->vel.y;
        vy = p->vel.y + 10;
        p->vel.y = vy;
        p->pos.z += p->vel.z;
        if (vy >= 0 && p->pos.y > p->groundY) {
            p->pos.y = p->groundY;
            Effect_Spawn_80069918(5, &p->pos);
            p->state--;
            if (p->state != 0) {
                p->vel.y = -p->vel.y / 3;
            }
        }
    }
}
