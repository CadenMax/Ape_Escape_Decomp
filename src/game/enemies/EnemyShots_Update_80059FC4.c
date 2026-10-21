#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Target {
    u8 pad[0x2C];
    u32 contact;                        // contact word (CollisionShape.contact): >> 28 = kind of hitter
} Target;

typedef struct Obj {
    Target *shape;                      // hit shape from EnemyShot_AddHitSphere (CollisionShape *)
    s32 owner;                          // owning object (EnemyShot_Spawn arg1)
    u8 *projectile;                     // Projectile * (kinds 1, 2, 10); its first byte becomes 1/2 when it ends
    u8 type;                            // shot kind; 0 = free slot
    u8 steerDelay;                      // missile: frames before it starts homing
    u8 startDelay;                      // frames the shot stays hidden and still before it moves
    u8 nearSpike;                       // missile: 1 once within ~0xC4 of Spike; then it stops homing and drops
    u8 unk10; // 0x10
    u8 frame;                           // banana: texture frame (u = frame * 32)
    u8 frameTimer;                      // banana: frames until the next texture frame (reload 2)
    u8 hide;                            // nonzero: not drawn this frame
    u8 u;                               // FT4 texture u (banana: frame << 5)
    u8 v;                               // FT4 texture v (banana 0x40)
    u8 pad16[6]; // 0x16
    s16 x; // 0x1C
    s16 y; // 0x1E
    s16 z; // 0x20
    s16 pad22; // 0x22
    s16 vx; // 0x24
    s16 vy; // 0x26
    s16 vz; // 0x28
    s16 ground; // 0x2A
    s16 pad2C; // 0x2C
    u16 timer; // 0x2E
} Obj;

extern Obj D_800B8DF0_enemyShots[];
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern void Effect_Spawn_80069918(s32, void *);
extern void EnemyShot_AddHitSphere_80059A74(Obj *, s32, s32, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);
extern void *memset(void *, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 SquareRoot0(s32);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void EnemyShots_Update_80059FC4(void) {
    Obj *p;
    s32 i;
    s32 d;
    s32 g;
    s32 k1;
    s32 k2;
    SVECTOR v10;
    SVECTOR v18;

    for (i = 15, p = D_800B8DF0_enemyShots; i >= 0; i--, p++) {
        if (p->type == 0) {
            continue;
        }

        if (p->startDelay != 0) {
            p->startDelay--;
            p->hide = 1;
            continue;
        }

        p->hide = 0;

        switch (p->type) {
        case 5:
            p->frameTimer--;

            if (p->ground > p->y) {
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
                p->vy += 6;

                if (p->frameTimer == 0) {
                    p->frameTimer = 2;

                    if (p->frame < 4) {
                        p->frame++;
                    }
                }

                if (p->y >= p->ground) {
                    p->y = p->ground;
                    Effect_Spawn_80069918(4, &p->x);
                }
            } else {
                if (p->frameTimer == 0) {
                    p->frameTimer = 2;

                    if (p->frame < 7) {
                        p->frame++;
                    }
                }

                if (++p->timer >= 0x5A) {
                    p->type = 0;
                }

                if (p->timer >= 0x3C) {
                    if (p->timer & 1) {
                        p->hide = 1;
                    }
                } else if ((p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (p->y - D_800EC2A0_player.posY) * (p->y - D_800EC2A0_player.posY) +
                               (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ) < 0x1900) {
                    p->frame = 0;
                    p->vy = -0x20;
                    p->timer = 0x3C;
                    p->vx = ((RND() >> 8) & 0x1F) - 0x10;
                    p->y += p->vy;
                    p->vz = ((RND() >> 8) & 0x1F) - 0x10;
                    p->frameTimer = 4;
                    EnemyShot_AddHitSphere_80059A74(p, 0x80, 0x600, 0);
                }
            }

            p->v = 0x40;
            p->u = (p->frame & 7) << 5;
            continue;
        case 6:
            p->timer++;
            D_800EC410_game.queryMode = 2;

            if (p->timer & 1) {
                p->ground = Ground_GetHeight_80043420(p->x, p->y, p->z);
            }

            if (p->ground - 0x40 < p->y || p->timer >= 0x5B || (p->shape != 0 && (p->shape->contact >> 28) == 6)) {
                p->type = 0;

                if ((p->y - p->ground >= 0 ? p->y - p->ground : -(p->y - p->ground)) < 0x154) {
                    p->y = p->ground;
                }

                Effect_Spawn_80069918(0x102, &p->x);
                Sound_PlaySE_800878D0(0x4D);
                Camera_Shake_80048A20(1);
                continue;
            }

            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            Effect_Spawn_80069918(0x1A, &p->x);

            if (!(p->timer & 3)) {
                Effect_Spawn_80069918(4, &p->x);
            }

            if (p->steerDelay != 0 && --p->steerDelay == 0) {
                Effect_Spawn_80069918(0x10B, &p->x);
            }

            if (p->nearSpike == 0) {
                if (p->steerDelay == 0) {
                memset(&v18, 0, 8);
                v18.vx = D_800EC2A0_player.moveX * 4 + D_800EC2A0_player.posX - p->x;
                v18.vy = (D_800EC2A0_player.moveY * 2 - 0x80) + D_800EC2A0_player.posY - p->y;
                v18.vz = D_800EC2A0_player.moveZ * 4 + D_800EC2A0_player.posZ - p->z;
                v10 = v18;
                VectorNormalSS(&v10, &v10);
                p->vx = (p->vx * 475) >> 9;
                p->vy = (p->vy * 475) >> 9;
                p->vz = (p->vz * 475) >> 9;
                p->vx += v10.vx >> 8;
                p->vy += v10.vy >> 8;
                p->vz += v10.vz >> 8;
                p->vx = (p->vx < -0x1C) ? -0x1C : (p->vx > 0x1C) ? 0x1C : p->vx;
                p->vy = (p->vy < -0x1A) ? -0x1A : (p->vy > 0x1A) ? 0x1A : p->vy;
                p->vz = (p->vz < -0x1C) ? -0x1C : (p->vz > 0x1C) ? 0x1C : p->vz;
                }
            } else {
                p->vy += 2;
            }

            g = p->y + 0x80;
            d = (p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (g - D_800EC2A0_player.posY) * (g - D_800EC2A0_player.posY) +
                (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ);

            if (d <= 0x960F) {
                p->nearSpike = 1;
            }

            if (d < 0x4000) {
                EnemyShot_AddHitSphere_80059A74(p, 0x28, 1, 0x200);
            }

            continue;
        case 7:
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;

            if (p->timer < 0x400) {
                p->vy += 4;
                if (p->vy >= 0x180) {
                    p->vy = 0x180;
                }

                if (p->vy > 0) {
                    p->ground = Ground_GetHeight_80043420(p->x, p->y, p->z);
                    if (p->y >= p->ground) {
                        p->y = p->ground;
                        p->vy = -0x14;
                        p->vx /= 4;
                        p->vz /= 4;
                        p->timer = 0x400;
                        Effect_Spawn_80069918(4, &p->x);
                    }
                }

                if (p->shape != 0 && (p->shape->contact >> 28) == 6) {
                    p->vx = -p->vx / 4;
                    p->vz = -p->vz / 4;
                    p->vy = -0x16;
                    p->timer = 0x400;
                    Effect_Spawn_80069918(4, &p->x);
                    p->ground = Ground_GetHeight_80043420(p->x, p->y, p->z);
                }

                if (SquareRoot0((p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ)) < 0x80) {
                    EnemyShot_AddHitSphere_80059A74(p, 0x20, 1, 0);
                }
            } else {
                p->vy += 8;

                if (p->y >= p->ground) {
                    p->vy = -p->vy / 2;
                    if (p->vy >= -7) {
                        p->type = 0;
                    } else if (p->vy < -0xA) {
                        Effect_Spawn_80069918(4, &p->x);
                    }
                }
            }

            p->timer++;
            continue;
        case 8:
        case 9:
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 4;

            if (p->timer < 0x400) {
                if (p->vy > 0) {
                    p->ground = Ground_GetHeight_80043420(p->x, p->y, p->z);
                    if (p->y >= p->ground) {
                        p->y = p->ground;
                        p->vy = -0x14;

                        if (p->type == 8) {
                            p->vx = p->vx * 4;
                            p->vz = p->vz * 4;
                        }

                        p->timer = 0x400;
                        Effect_Spawn_80069918(5, &p->x);
                    }

                    if (SquareRoot0((p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ)) < 0x80) {
                        EnemyShot_AddHitSphere_80059A74(p, 0x50, 0, 0);
                    }
                }
            } else {
                if (p->y >= p->ground) {
                    p->vy = -p->vy / 2;
                    if (p->vy >= -7) {
                        p->type = 0;
                    } else if (p->vy < -0xA) {
                        Effect_Spawn_80069918(4, &p->x);
                    }
                }
            }

            p->timer++;
            continue;
        case 10:
            if (p->projectile[0] - 1 < 2U) {
                p->type = 0;
                Effect_Spawn_80069918(0x102, &p->x);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x4D);
            }

            continue;
        case 1:
        case 2:
            if (p->projectile[0] - 1 < 2U) {
                p->type = 0;
            }

            continue;
        case 3:
            if (p->timer == 0) {
                EnemyShot_AddHitSphere_80059A74(p, 0xC8, 0, 0x102);
            }

            if (p->timer == 1) {
                p->type = 0;
            }

            p->timer++;
            continue;
        case 4:
            if (p->timer == 0) {
                EnemyShot_AddHitSphere_80059A74(p, 0xC8, 1, 0x201);
            }

            if (p->timer == 1) {
                p->type = 0;
            }

            p->timer++;
            continue;
        default:
            continue;
        }
    }
}
