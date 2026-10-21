#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"
#define ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;
extern s16 D_800AFB02_barrierFlag;
extern u16 D_800AE9D0_rand1;

extern void Sound_StopSE_80088144(s32, s32);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);

// The barrier position is hard-coded (x -0x1400, z -0x1A00 to -0x1E00). Room 0x54's Mechanism_BarrierFlag turns it off through D_800AFB02_barrierFlag.
s32 Mechanism_FlagZapBarrierUpdate_80142508(Mechanism *self) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR rot;
    VECTOR pos;
    Eff *e;
    s32 i;
    s32 j;
    s32 d;
    s32 c;
    SVECTOR *pp;
    u16 t;

    if (self->state == 0) {
        if (D_800AFB02_barrierFlag == 1) {
            RoomObj *e;
            self->state = 1;
            e = &D_800EC410_game.roomObjs[self->roomObj];
            e->flags |= 0x8000;
            Sound_StopSE_80088144(0x66, self->unk16);
        } else {
            for (i = 0; i < 8; i++) {
                p1.vx = -0x1400;
                d = ((i + 1) << 10) / 9;
                pp = &p1;
                p0.vx = -0x1400;
                p0.vz = -0x1A00;
                p1.vz = -0x1E00;
                p0.vy = p1.vy = -0x1800 - d;
                c = (u8)D_800EC410_game.frame;
                t = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = t;
                Effect_DrawBolt_8006F2D4(&p0, pp, c * (t >> 8));
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                Effect_DrawBolt_8006F2D4(&p0, pp, (u8)D_800EC410_game.frame * (D_800AE9D0_rand1 >> 8));
            }

            rot.vx = -0x1400;
            rot.vy = -0x1A00;
            rot.vz = -0x1C00;
            Sound_SetSEPosVolume_80087C0C(0x66, self->unk16, 0x1800, &rot);

            if (ABS(D_800EC2C4_playerPosX - -0x1400) < 0x81) {
                if (ABS(D_800EC2CC_playerPosZ - -0x1C00) < 0x201) {
                    if (ABS(D_800EC2C8_playerPosY - -0x1840) < 0x401) {
                        rot.vx = -0x1000;
                        rot.vy = 0;
                        rot.vz = 0;
                        pos.vx = D_800EC2A0_player.posX + 0x40;
                        pos.vy = D_800EC2A0_player.posY;
                        pos.vz = D_800EC2A0_player.posZ;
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
    }

    return 0;
}
