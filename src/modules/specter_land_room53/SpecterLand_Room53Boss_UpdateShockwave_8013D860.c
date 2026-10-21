#include "ctx.h"
#include "room53boss.h"

typedef struct {
    s32 x, y, z;
    u8 padC[0x20 - 0xC];
    s16 radius;                         // CollisionShape.radius: the ring radius (r1)
    s16 height;                         // CollisionShape.height: the ring half width (|r1 - r2|)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (0x200)
} Eff;

extern Room53BossShockwave D_80140900_shockwave;
extern MATRIX D_800B1C90_rotX90Matrix;
extern u16 D_800AE9D0_rand1;
extern s32 D_801408C4_lockOnWait;
extern u8 D_80140394_effectScripts[];

extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Room53Boss_ClearLockOns_8013E8C0(void);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
extern void Effect_DrawRing_8006FA70(Room53BossShockwave *);
extern s32 rcos(s32);
extern s32 rsin(s32);

void SpecterLand_Room53Boss_UpdateShockwave_8013D860(void) {
    SVECTOR v;
    Room53BossShockwave *b;
    Room53BossShockwave *p;
    s32 i;
    s32 j;
    s32 ang;
    s32 sw;
    s32 sh;
    u32 sc;

    b = &D_80140900_shockwave;
    if (b->state == 1) {
        if (--b->timer == 0) {
            b->state = 2;
            Sound_PlaySE_800878D0(0x8E);
            Sound_PlaySE_800878D0(0x92);
            Sound_PlaySE_800878D0(0x95);
        }
    }

    if (b->state == 2) {
        if (++b->timer >= 0x1F) {
            b->state = 3;
            b->addShape = 1;
            b->n = 0x20;
            b->angle = 0x38E;
            b->clut = 0x7C2C;
            b->timer = 0;
            b->cy = 0;
            b->cx = 0;
            b->uv = 0x3F2F0008;
            b->color = 0x909090;
            b->m = D_800B1C90_rotX90Matrix;
            Camera_Shake_80048A20(1);
            SpecterLand_Room53Boss_ClearLockOns_8013E8C0();
            D_801408C4_lockOnWait = 0x3C;
            Sound_PlaySE_800878D0(0x94);
            Sound_PlaySE_800878D0(0x95);
        } else {
            for (j = 0; j < 4; j++) {
                v.vx = (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 4;
                v.vy = -0x3800;
                v.vz = 0x10B8;
                Effect_SpawnFrom_8006974C(j / 2 + 0xC9, &v, D_80140394_effectScripts, 0);
            }

            Camera_Shake_80048A20(0);
        }
    }

    if (b->state == 3) {
        b->outerZ = -0x200;
        b->r1 = b->timer * 96 + 0x100 + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2;
        b->r2 = b->timer * 96 + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2;
        b->m = D_800B1C90_rotX90Matrix;
        b->color += 0xFFFDFDFE;
        p = b;

        if (b->shape != 0 && (b->shape->contact >> 28) == 6) {
            b->addShape = 0;
        } else if (b->addShape != 0) {
            b->shape = (Room53BossShape *)Collision_AllocShape_80072280();
            if (b->shape != 0) {
                s16 d = p->r1 - p->r2;
                ((Eff *)b->shape)->x = p->pos.vx;
                ((Eff *)b->shape)->y = p->pos.vy - 0x80;
                ((Eff *)b->shape)->z = p->pos.vz;
                ((Eff *)b->shape)->radius = p->r1;
                ((Eff *)b->shape)->height = abs(d);
                ((Eff *)b->shape)->unk24 = 0x201;
                ((Eff *)b->shape)->flags = 0x200;
                Collision_Set_80071EA4(0x10, (Eff *)b->shape, 0);
            }
        }

        Effect_DrawRing_8006FA70(p);
        sw = p->r1;
        sh = p->r2;
        sc = p->color;
        p->r1 += (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2 - 0x100;
        p->color = (p->color & 0xFEFEFE) >> 1;
        p->r2 += (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2 - 0x100;
        Effect_DrawRing_8006FA70(p);
        p->r1 = sw;
        p->r2 = sh;
        p->color = sc;
        ang = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xFF) * 8 + 0x800;

        for (i = 0; i < 8; i++) {
            v.vx = (rcos(ang) * p->r1) >> 12;
            v.vy = -0x3680;
            v.vz = ((rsin(ang) * p->r1) >> 12) + 0x12B8;
            Effect_SpawnFrom_8006974C(i / 4 + 0xC9, &v, D_80140394_effectScripts, 0);
        }

        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F) == 0) {
            Sound_PlaySE_800878D0(0x95);
            Camera_Shake_80048A20(0);
        }

        if (++b->timer >= 0x29) {
            b->state = 0;
        }
    }
}
