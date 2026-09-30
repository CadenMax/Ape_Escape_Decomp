#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Target {
    u8 pad[0x2C];
    u32 unk2C;
} Target;

typedef struct Obj {
    /* 0x00 */ Target *unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 *unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[6];
    /* 0x1C */ s16 x;
    /* 0x1E */ s16 y;
    /* 0x20 */ s16 z;
    /* 0x22 */ s16 pad22;
    /* 0x24 */ s16 vx;
    /* 0x26 */ s16 vy;
    /* 0x28 */ s16 vz;
    /* 0x2A */ s16 ground;
    /* 0x2C */ s16 pad2C;
    /* 0x2E */ u16 timer;
} Obj;

extern Obj D_800B8DF0_weapons[];
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern void Effect_Spawn_80069918(s32, void *);
extern void Weapon_AddHitSphere_80059A74(Obj *, s32, s32, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);
extern void *func_800A3820(void *, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_800303E0(s32);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void Weapons_Update_80059FC4(void) {
    Obj *p;
    s32 i;
    s32 d;
    s32 g;
    s32 k1;
    s32 k2;
    SVECTOR v10;
    SVECTOR v18;

    for (i = 15, p = D_800B8DF0_weapons; i >= 0; i--, p++) {
        if (p->unkC == 0) {
            continue;
        }
        if (p->unkE != 0) {
            p->unkE--;
            p->unk13 = 1;
            continue;
        }
        p->unk13 = 0;
        switch (p->unkC) {
        case 5:
            p->unk12--;
            if (p->ground > p->y) {
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
                p->vy += 6;
                if (p->unk12 == 0) {
                    p->unk12 = 2;
                    if (p->unk11 < 4) {
                        p->unk11++;
                    }
                }
                if (p->y >= p->ground) {
                    p->y = p->ground;
                    Effect_Spawn_80069918(4, &p->x);
                }
            } else {
                if (p->unk12 == 0) {
                    p->unk12 = 2;
                    if (p->unk11 < 7) {
                        p->unk11++;
                    }
                }
                if (++p->timer >= 0x5A) {
                    p->unkC = 0;
                }
                if (p->timer >= 0x3C) {
                    if (p->timer & 1) {
                        p->unk13 = 1;
                    }
                } else if ((p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (p->y - D_800EC2A0_player.posY) * (p->y - D_800EC2A0_player.posY) +
                               (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ) < 0x1900) {
                    p->unk11 = 0;
                    p->vy = -0x20;
                    p->timer = 0x3C;
                    p->vx = ((RND() >> 8) & 0x1F) - 0x10;
                    p->y += p->vy;
                    p->vz = ((RND() >> 8) & 0x1F) - 0x10;
                    p->unk12 = 4;
                    Weapon_AddHitSphere_80059A74(p, 0x80, 0x600, 0);
                }
            }
            p->unk15 = 0x40;
            p->unk14 = (p->unk11 & 7) << 5;
            continue;
        case 6:
            p->timer++;
            D_800EC410_game.queryMode = 2;
            if (p->timer & 1) {
                p->ground = Ground_GetHeight_80043420(p->x, p->y, p->z);
            }
            if (p->ground - 0x40 < p->y || p->timer >= 0x5B || (p->unk0 != 0 && (p->unk0->unk2C >> 28) == 6)) {
                p->unkC = 0;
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
            if (p->unkD != 0 && --p->unkD == 0) {
                Effect_Spawn_80069918(0x10B, &p->x);
            }
            if (p->unkF == 0) {
                if (p->unkD == 0) {
                func_800A3820(&v18, 0, 8);
                v18.vx = D_800EC2A0_player.moveX * 4 + D_800EC2A0_player.posX - p->x;
                v18.vy = (D_800EC2A0_player.moveY * 2 - 0x80) + D_800EC2A0_player.posY - p->y;
                v18.vz = D_800EC2A0_player.moveZ * 4 + D_800EC2A0_player.posZ - p->z;
                v10 = v18;
                func_80030200(&v10, &v10);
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
                p->unkF = 1;
            }
            if (d < 0x4000) {
                Weapon_AddHitSphere_80059A74(p, 0x28, 1, 0x200);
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
                if (p->unk0 != 0 && (p->unk0->unk2C >> 28) == 6) {
                    p->vx = -p->vx / 4;
                    p->vz = -p->vz / 4;
                    p->vy = -0x16;
                    p->timer = 0x400;
                    Effect_Spawn_80069918(4, &p->x);
                    p->ground = Ground_GetHeight_80043420(p->x, p->y, p->z);
                }
                if (func_800303E0((p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ)) < 0x80) {
                    Weapon_AddHitSphere_80059A74(p, 0x20, 1, 0);
                }
            } else {
                p->vy += 8;
                if (p->y >= p->ground) {
                    p->vy = -p->vy / 2;
                    if (p->vy >= -7) {
                        p->unkC = 0;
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
                        if (p->unkC == 8) {
                            p->vx = p->vx * 4;
                            p->vz = p->vz * 4;
                        }
                        p->timer = 0x400;
                        Effect_Spawn_80069918(5, &p->x);
                    }
                    if (func_800303E0((p->x - D_800EC2A0_player.posX) * (p->x - D_800EC2A0_player.posX) + (p->z - D_800EC2A0_player.posZ) * (p->z - D_800EC2A0_player.posZ)) < 0x80) {
                        Weapon_AddHitSphere_80059A74(p, 0x50, 0, 0);
                    }
                }
            } else {
                if (p->y >= p->ground) {
                    p->vy = -p->vy / 2;
                    if (p->vy >= -7) {
                        p->unkC = 0;
                    } else if (p->vy < -0xA) {
                        Effect_Spawn_80069918(4, &p->x);
                    }
                }
            }
            p->timer++;
            continue;
        case 10:
            if (p->unk8[0] - 1 < 2U) {
                p->unkC = 0;
                Effect_Spawn_80069918(0x102, &p->x);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x4D);
            }
            continue;
        case 1:
        case 2:
            if (p->unk8[0] - 1 < 2U) {
                p->unkC = 0;
            }
            continue;
        case 3:
            if (p->timer == 0) {
                Weapon_AddHitSphere_80059A74(p, 0xC8, 0, 0x102);
            }
            if (p->timer == 1) {
                p->unkC = 0;
            }
            p->timer++;
            continue;
        case 4:
            if (p->timer == 0) {
                Weapon_AddHitSphere_80059A74(p, 0xC8, 1, 0x201);
            }
            if (p->timer == 1) {
                p->unkC = 0;
            }
            p->timer++;
            continue;
        default:
            continue;
        }
    }
}
