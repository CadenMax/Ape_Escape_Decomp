#include "ctx.h"
#include "specterboss2.h"

extern Boss2Mortar D_80145390_mortars[];
extern Boss2Ctl D_80144BE8_bossCtl;
extern u8 D_80143F00_fxScripts[];
extern u8 D_80144260_mortarMarkRing[];
extern Boss2Part D_80144460_bossParts[];
extern u16 D_800AE9D0_rand1;

extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Boss2_DropItem_8013DA54(void *);
extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern void SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(Boss2Mortar *, void *, s32, s32);
extern void Effect_DrawTexturedSphere_8006E614(void *, s32, s32, s32);

void SpecterLand_Boss2_UpdateMortars_8013F198(void) {
    Boss2Mortar *p;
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
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            if (p->y < -0x4200) {
                p->state = 2;
                p->vy = 0;
                p->x = (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 12;
                p->z = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4 + 0x6CD;
                func_800A3820(&markPos, 0, 8);
                markPos.vx = p->x;
                markPos.vy = -0x3020;
                markPos.vz = p->z;
                ringPos = markPos;
                Effect_SpawnRings_800702E4(&ringPos, D_80144260_mortarMarkRing, 2, 0x14, 0);
            }
            break;
        case 2:
            p->x += p->vx;
            p->y += p->vy;
            t = p->vy;
            t += 7;
            p->vy = t;
            p->z += p->vz;
            if (t >= 0x80) {
                p->vy = 0x80;
            }
            if (p->y >= -0x3000) {
                p->y = -0x3020;
                p->state = 3;
                p->timer = 0x28;
                Effect_Spawn_80069918(0x112, &p->x);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x4D);
            }
            SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(p, D_80144460_bossParts, 0x80, 0x200);
            break;
        case 3:
            if (--p->timer == 0) {
                p->state = 0;
                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1) && D_80144BE8_bossCtl.itemDropped == 0) {
                    D_80144BE8_bossCtl.itemDropped = 1;
                    SpecterLand_Boss2_DropItem_8013DA54(&p->x);
                }
            }
            Effect_SpawnFrom_8006974C(0xCB, &p->x, D_80143F00_fxScripts, 0);
            Effect_SpawnFrom_8006974C(0xCC, &p->x, D_80143F00_fxScripts, 0);
            SpecterLand_Boss2_AddHitSphereNoFlags_8013D450(p, D_80144460_bossParts, 0x80, 0x200);
            break;
        }
        if (p->state != 3) {
            Effect_DrawTexturedSphere_8006E614(&p->x, (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) + 0x40, 5, 0x404040);
            Effect_DrawTexturedSphere_8006E614(&p->x, (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x30, 1, 0x404040);
            if (p->y >= -0x39FF) {
                p->y += 0x60;
                Effect_SpawnFrom_8006974C(0xCB, &p->x, D_80143F00_fxScripts, 0);
                Effect_SpawnFrom_8006974C(0xCC, &p->x, D_80143F00_fxScripts, 0);
                Effect_SpawnFrom_8006974C(0xCC, &p->x, D_80143F00_fxScripts, 0);
                p->y -= 0x60;
            }
        }
    }
}
