#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x60];
    u16 unk60;
    u8 pad62[0x16];
} DrawBuf;

typedef struct {
    Tag tag;
    u32 tpage;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
} PolyG3T;

typedef struct {
    s16 vx, vy, vz, pad;
} Vec8;

typedef struct {
    s16 x, y, z;
    s8 life;
    u8 pad7;
    s8 dx, dy, dz;
    u8 padB;
} Spark;

typedef struct {
    s32 otz;
    s32 sxy[3];
    Vec8 v[3];
} Scr;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern Spark D_800BAF60_streaks[8];
extern MATRIX D_800E7980_viewMatrix;
extern void memset(void *, s32, s32);
extern void Effect_SpawnStreak_8006E13C(Vec8 *, Vec8 *, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Updates and draws the 8 D_800BAF60_streaks streaks (two Gouraud triangles each, apex at pos + 6 * velocity, fading to black); while Spike is in state 6 (pushed) spawns one each frame at his position with velocity -move. Called by Effects_UpdatePools_8006AA58.
void Effect_UpdateStreaks_8006E220(void) {
    Vec8 pos;
    Vec8 v;
    Vec8 vel;
    Scr *scr = (Scr *)0x1F800000;
    Spark *e;
    PolyG3T *p;
    Tag *ot;
    s32 i, j;
    s32 s;

    if (D_800EC2A0_player.state == 6) {
        memset(&v, 0, 8);
        v.vx = D_800EC2A0_player.posX;
        v.vy = D_800EC2A0_player.posY;
        v.vz = D_800EC2A0_player.posZ;
        pos = v;
        memset(&vel, 0, 8);
        vel.vx = -D_800EC2A0_player.moveX;
        vel.vz = -D_800EC2A0_player.moveZ;
        v = vel;
        Effect_SpawnStreak_8006E13C(&pos, &v, 0);
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    p = (PolyG3T *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 7; i >= 0; i--) {
        e = &D_800BAF60_streaks[i];
        if (e->life == 0) {
            continue;
        }

        e->x += e->dx;
        e->y += e->dy;
        e->z += e->dz;
        s = e->life + 1;
        e->life--;
        scr->v[0].vx = e->x - s;
        scr->v[0].vy = e->y - s;
        scr->v[0].vz = e->z - s;
        scr->v[1].vx = e->x + s;
        scr->v[1].vy = e->y + s;
        scr->v[1].vz = e->z + s;
        scr->v[2].vx = e->x + e->dx * 6;
        scr->v[2].vy = e->y + e->dy * 6;
        scr->v[2].vz = e->z + e->dz * 6;

        for (j = 2; j > 0; j--) {
            gte_ldv3c(scr->v);
            gte_rtpt();
            gte_stsxy3c(scr->sxy);
            gte_stszotz(&scr->otz);

            if ((u32)(scr->otz - 1) < 0xFFF) {
                p->tag.len = 7;
                p->tpage = 0xE1000220;
                p->c0 = 0x336E5A3C;
                p->c1 = 0x6E5A3C;
                p->c2 = 0;
                p->xy0 = scr->sxy[0];
                p->xy1 = scr->sxy[1];
                p->xy2 = scr->sxy[2];
                p->tag.addr = ot[scr->otz].addr;
                ot[scr->otz].addr = (u32)p;
                scr->v[0].vx = D_800BAF60_streaks[i].x + s;
                scr->v[1].vx = D_800BAF60_streaks[i].x - s;
                scr->v[0].vy = D_800BAF60_streaks[i].y + s;
                scr->v[1].vy = D_800BAF60_streaks[i].y - s;
                p++;
            }
        }
    }

    D_800EC410_game.prim = (u8 *)p;
}
