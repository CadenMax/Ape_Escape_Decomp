#include "ctx.h"
#include "player.h"
#include "game.h"
#include "tvtowerboss.h"

extern TVBossMissile D_801442D0_missiles[];
extern Player D_800EC2A0_player;
extern TVBossCtl D_80143EF8_bossCtl;
extern u16 D_800AE9D0_rand1;
extern VECTOR T_80143250;
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800F4D00_itemModel1[];
extern u8 D_800E7DC0_projVerts[];
extern Game D_800EC410_game;

extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Effect_Spawn_80069918(s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void TVTower_Boss_DropItem_8013DB04(void *);
extern void TVTower_AddAttackShapeFlat_8013D500(TVBossMissile *, void *, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
extern void Matrix_FromDir_8001486C(void *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_8002FF70(void *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, void *);
extern void Model_Draw_80017CF4(void *, void *, void *);

void TVTower_Boss_UpdateMissiles_8013DF68(void *owner) {
    MATRIX m;
    SVECTOR d;
    VECTOR v2;
    VECTOR v;
    TVBossMissile *p;
    s32 i;
    u32 t;

    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->pos.active == 0) {
            continue;
        }
        p->pos.timer--;
        switch (p->state) {
        case 0:
            p->vel.vx = p->vel.vx * 7 / 8;
            p->vel.vy = p->vel.vy * 3 / 4;
            p->vel.vz = p->vel.vz * 7 / 8;
            if (p->pos.timer == 0) {
                p->state = 1;
                p->pos.timer = 0x12;
            }
            break;
        case 1:
            d.vx = D_800EC2A0_player.posX - p->pos.vx;
            d.vy = D_800EC2A0_player.posY - p->pos.vy;
            d.vz = D_800EC2A0_player.posZ - p->pos.vz;
            func_80030200(&d, &d);
            if (p->pos.timer == 0) {
                p->state = 2;
                p->pos.timer = 0xB4;
                p->vel.vx = d.vx / 128;
                p->vel.vy = d.vy / 128;
                p->vel.vz = d.vz / 128;
                Effect_Spawn_80069918(0x27, &D_801442D0_missiles[i].pos);
            } else {
                p->vel.vx = d.vx / 256;
                p->vel.vy = d.vy / 256;
                p->vel.vz = d.vz / 256;
            }
            break;
        case 2:
            if (p->pos.timer == 0 || p->pos.vy >= -0x1020 ||
                (p->shape != 0 && ((t = p->shape->contact >> 28) == 6 || t == 10 || t == 11))) {
                p->pos.active = 0;
                p->pos.vy = -0x1020;
                Effect_Spawn_80069918(0x102, &D_801442D0_missiles[i].pos);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x4D);
                if (D_80143EF8_bossCtl.itemDropped == 0 && !(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1)) {
                    TVTower_Boss_DropItem_8013DB04(&D_801442D0_missiles[i].pos);
                    D_80143EF8_bossCtl.itemDropped = 1;
                }
            }
            break;
        }
        if (p->pos.active != 0) {
            TVTower_AddAttackShapeFlat_8013D500(p, owner, 0x50, 0x200);
            if (p->pos.timer & 1) {
                Effect_Spawn_80069918(5, &D_801442D0_missiles[i].pos);
            }
            p->pos.vx += p->vel.vx;
            p->pos.vy += p->vel.vy;
            p->pos.vz += p->vel.vz;
        }
    }
    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->pos.active != 0) {
            func_800A3820(&v, 0, 16);
            v.vx = p->pos.vx;
            v.vy = p->pos.vy;
            v.vz = p->pos.vz;
            v2 = v;
            Shadow_Draw_8001F624(&v2, -0x1010, 0x80, 0);
            Matrix_FromDir_8001486C(&D_801442D0_missiles[i].vel, &m);
            v = T_80143250;
            func_80030E80(&m, &v);
            m.t[0] = p->pos.vx;
            m.t[1] = p->pos.vy;
            m.t[2] = p->pos.vz;
            func_8002FF70(D_800E7980_viewMatrix, &m, &m);
            Model_ProjectRigid_800161E0(D_800F4D00_itemModel1, &m, D_800E7DC0_projVerts);
            Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, D_800F4D00_itemModel1);
        }
    }
}
