#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"
#define ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 radius;                         // CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Eff;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;

extern void Sound_StopSE_80088144(s32, s32);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);

s32 Mechanism_ZapBarrierUpdate_8013D388(Mechanism *self) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR rot;
    VECTOR pos;
    Eff *e;
    s32 i;
    s32 d;
    s32 c;
    s32 dz;
    SVECTOR *pp;
    u16 t;
    Mechanism *ent;
    Player *pl;
    s32 dx;
    s32 x;
    s32 z;

    if (self->state == 0) {
        ent = &D_800EC410_game.mechanisms[self->unk8];
        if (ent->state >= 2) {
            self->state = 1;
            Sound_StopSE_80088144(0x66, self->unk16);
        } else {
            for (i = 0; i < 5; i++) {
                p1.vx = 0xD80;
                d = -((i + 1) * 0x2C0) / 6;
                pp = &p1;
                p0.vx = 0xD80;
                p0.vz = -0x300;
                p1.vz = -0x700;
                p0.vy = p1.vy = d;
                c = (u8)D_800EC410_game.frame;
                t = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = t;
                Effect_DrawBolt_8006F2D4(&p0, pp, c * (t >> 8));
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                Effect_DrawBolt_8006F2D4(&p0, pp, (u8)D_800EC410_game.frame * (D_800AE9D0_rand1 >> 8));
            }

            rot.vx = 0xD00;
            rot.vy = -0x12E;
            rot.vz = -0x500;
            Sound_SetSEPosVolume_80087C0C(0x66, self->unk16, 0x1800, &rot);
            pl = &D_800EC2A0_player;
            x = pl->posX;
            dx = x - 0xD80;
            if (dx < 0) {
                dx = -dx;
            }

            if (dx < 0x101) {
                z = pl->posZ;
                dz = ABS(z + 0x500);
                if (dz < 0x201) {
                    rot.vz = 0;
                    rot.vy = 0;
                    rot.vx = 0;
                    pos.vx = x;
                    pos.vz = z;
                    pos.vy = pl->posY;

                    if (dz < 0x1C1) {
                        pos.vx = x + 0x40;
                        rot.vx = -0x1000;
                    } else if (z >= -0x4FF) {
                        pos.vz = z - 0x40;
                        rot.vz = 0x1000;
                    } else {
                        pos.vz = z + 0x40;
                        rot.vz = -0x1000;
                    }

                    e = Collision_AllocShape_80072280();
                    if (e != 0) {
                        e->rot = rot;
                        e->pos.vx = pos.vx;
                        e->pos.vy = pos.vy;
                        e->pos.vz = pos.vz;
                        e->radius = 0x80;
                        e->unk24 = 0x401;
                        e->flags = 0x202;
                        Collision_Set_80071EA4(6, e, 0);
                    }
                }
            }
        }
    }

    return 0;
}
