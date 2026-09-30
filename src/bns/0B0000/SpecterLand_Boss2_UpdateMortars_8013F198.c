#include "ctx.h"

typedef struct {
    s16 vx, vy, vz;
} Vec3;

typedef struct {
    s32 unk0;
    Vec3 pos;
    u8 state;
    u8 padB;
    s16 vx;
    s16 vy;
    s16 vz;
    u16 timer;
} Obj;

typedef struct {
    u8 pad[0x1F];
    u8 unk1F;
} Ctl;

extern Obj D_80145390_mortars[];
extern Ctl D_80144BE8_bossCtl;
extern u8 D_80143F00_fxScripts[];
extern u8 D_80144260_mortarMarkRing[];
extern u8 D_80144460_bossParts[];
extern u16 D_800AE9D0_rand1;

extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Boss2_DropItem_8013DA54(void *);
extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern void SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(Obj *, void *, s32, s32);
extern void func_8006E614(void *, s32, s32, s32);

void SpecterLand_Boss2_UpdateMortars_8013F198(void) {
    Obj *p;
    s32 i;
    s16 t;
    SVECTOR ringPos;
    SVECTOR markPos;

    for (i = 7, p = D_80145390_mortars; i >= 0; i--, p++) {
        if (p->state == 0) {
            continue;
        }
        switch (p->state) {
        case 1:
            p->pos.vx += p->vx;
            p->pos.vy += p->vy;
            p->pos.vz += p->vz;
            if (p->pos.vy < -0x4200) {
                p->state = 2;
                p->vy = 0;
                p->pos.vx = (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 12;
                p->pos.vz = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4 + 0x6CD;
                func_800A3820(&markPos, 0, 8);
                markPos.vx = p->pos.vx;
                markPos.vy = -0x3020;
                markPos.vz = p->pos.vz;
                ringPos = markPos;
                Effect_SpawnRings_800702E4(&ringPos, D_80144260_mortarMarkRing, 2, 0x14, 0);
            }
            break;
        case 2:
            p->pos.vx += p->vx;
            p->pos.vy += p->vy;
            t = p->vy;
            t += 7;
            p->vy = t;
            p->pos.vz += p->vz;
            if (t >= 0x80) {
                p->vy = 0x80;
            }
            if (p->pos.vy >= -0x3000) {
                p->pos.vy = -0x3020;
                p->state = 3;
                p->timer = 0x28;
                Effect_Spawn_80069918(0x112, &p->pos);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x4D);
            }
            SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(p, D_80144460_bossParts, 0x80, 0x200);
            break;
        case 3:
            if (--p->timer == 0) {
                p->state = 0;
                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1) && D_80144BE8_bossCtl.unk1F == 0) {
                    D_80144BE8_bossCtl.unk1F = 1;
                    SpecterLand_Boss2_DropItem_8013DA54(&p->pos);
                }
            }
            Effect_SpawnFrom_8006974C(0xCB, &p->pos, D_80143F00_fxScripts, 0);
            Effect_SpawnFrom_8006974C(0xCC, &p->pos, D_80143F00_fxScripts, 0);
            SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(p, D_80144460_bossParts, 0x80, 0x200);
            break;
        }
        if (p->state != 3) {
            func_8006E614(&p->pos, (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) + 0x40, 5, 0x404040);
            func_8006E614(&p->pos, (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x30, 1, 0x404040);
            if (p->pos.vy >= -0x39FF) {
                p->pos.vy += 0x60;
                Effect_SpawnFrom_8006974C(0xCB, &p->pos, D_80143F00_fxScripts, 0);
                Effect_SpawnFrom_8006974C(0xCC, &p->pos, D_80143F00_fxScripts, 0);
                Effect_SpawnFrom_8006974C(0xCC, &p->pos, D_80143F00_fxScripts, 0);
                p->pos.vy -= 0x60;
            }
        }
    }
}
