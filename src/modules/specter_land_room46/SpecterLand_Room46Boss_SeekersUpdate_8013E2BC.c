#include "ctx.h"
#include "player.h"
#include "room46boss.h"

extern Room46BossSeeker D_80141D20_seekers[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern Room46BossCtl D_80141880_bossCtl;
extern Room46BossBody D_80142260_bossBody;

extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void Collision_Set_80071EA4(s32, VECTOR *, void *);
extern void Target_Add_8007CDE8(Room46BossVec3 *);
extern void Collision_Remove_80072078(VECTOR *);
extern void Target_Remove_8007CE24(Room46BossVec3 *);
extern void SpecterLand_SeekerDropItem_8013DE94(SVECTOR *);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Effect_SpawnZigzag_80070BD0(Room46BossVec3 *, s32, s32, s32);
extern void SpecterLand_AddHitSphere_8013D890(void **, void *, s32, s16);
extern s32 SpecterLand_DrawModel_8013D63C(Room46BossSeeker *, VECTOR *, s32);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)
#define ABS(x) ((x) < 0 ? -(x) : (x))

// Up to 8 seekers: modes 0-3 steer toward Spike, mode 4 dashes from side to side while drifting toward +z; each
// bursts once timer > limit or at z >= -0xC3F. Two attack-shape contacts (contact kind 0xB) destroy one; the
// first knocks it away from Spike.
void SpecterLand_Room46Boss_SeekersUpdate_8013E2BC(void) {
    VECTOR sc;
    SVECTOR v;
    SVECTOR d;
    Room46BossSeeker *o;
    s32 i;
    s32 c;
    s32 len;
    u16 r;

    for (i = 7, o = D_80141D20_seekers; i >= 0; i--, o++) {
        if (o->state == 0) {
            continue;
        }

        if (o->delay != 0) {
            o->delay--;
            continue;
        }

        v.vx = o->pos.vx;
        v.vy = o->pos.vy;
        v.vz = o->pos.vz;
        sc.vx = 0x1800;
        sc.vy = 0x1800;
        sc.vz = 0x1800;

        if (o->state == 1) {
            Effect_Spawn_80069918(0x113, &v);
            Sound_PlaySE_800878D0(0x18);
            o->state = 2;
            Collision_Set_80071EA4(4, &o->pos, &D_80142260_bossBody);
            o->attack = 1;
            o->collFlags = 0x200;
            o->radius = 0x60;
            o->height = 0x40;
            Target_Add_8007CDE8(&o->cur);
        } else if (o->state == 3) {
            o->state = 0;
            Collision_Remove_80072078(&o->pos);
            Target_Remove_8007CE24(&o->cur);
        } else {
            o->pos.vx += o->vel.vx;
            o->pos.vy += o->vel.vy;
            o->pos.vz += o->vel.vz;

            if (o->timer & 1) {
                Effect_Spawn_80069918(9, &v);
            }

            if (o->pos.vz >= -0xC3F || o->timer > o->limit) {
                Effect_Spawn_80069918(0x102, &v);
                Sound_PlaySE_800878D0(0x4D);
                o->timer = 0;
                o->state = 3;
            } else if (o->state == 2 && (o->contact >> 28) == 0xB) {
                if (--o->hp == 0) {
                    Effect_Spawn_80069918(0x102, &v);
                    Sound_PlaySE_800878D0(0x4D);
                    o->timer = 0;
                    o->state = 3;

                    if (D_80141880_bossCtl.itemDropped == 0 && !((RAND() >> 8) & 1)) {
                        SpecterLand_SeekerDropItem_8013DE94(&v);
                        D_80141880_bossCtl.itemDropped = 1;
                    }
                } else {
                    o->state = 4;
                    Effect_Spawn_80069918(0x113, &v);
                    o->knockTimer = 0x20;
                    o->vel.vx = o->pos.vx - D_800EC2A0_player.posX;
                    o->vel.vy = 0;
                    o->vel.vz = o->pos.vz - D_800EC2A0_player.posZ;
                    VectorNormalSS((SVECTOR *)&o->vel, (SVECTOR *)&o->vel);
                    o->vel.vx >>= 5;
                    o->vel.vz >>= 5;
                    o->mode = (RAND() >> 8) & 1;
                    Sound_PlaySE_800878D0(0x67);
                }
            }

            if (o->state == 4) {
                o->vel.vx = o->vel.vx * 3 / 4;
                o->vel.vz = o->vel.vz * 3 / 4;

                if (--o->knockTimer == 0) {
                    o->state = 2;
                }

                if ((o->timer & 3) == 0) {
                    Effect_SpawnZigzag_80070BD0(&o->cur, 1, 0, 0x20);
                }
            }

            d.vx = D_800EC2A0_player.posX - o->pos.vx;
            d.vy = D_800EC2A0_player.posY - (s16)(o->pos.vy + 0x80);
            d.vz = D_800EC2A0_player.posZ - o->pos.vz;
            len = VectorNormalSS(&d, &d);

            if (o->knockTimer == 0) {
                switch (o->mode) {
                case 0:
                    if (len <= 0x3FFFF && o->limit == 0xFFFF) {
                        o->limit = 0xF0;
                    }

                    o->vel.vx = (o->vel.vx * 31 >> 5) + (d.vx >> 10);
                    o->vel.vz = (o->vel.vz * 31 >> 5) + (d.vz >> 10);
                    o->vel.vx = o->vel.vx < -0x1C ? -0x1C : (o->vel.vx > 0x1C ? 0x1C : o->vel.vx);
                    o->vel.vz = o->vel.vz < -0x1C ? -0x1C : (o->vel.vz > 0x1C ? 0x1C : o->vel.vz);

                    if (((RAND() >> 8) & 0x1F) == 0) {
                        Sound_PlaySE_800878D0(0x97);
                    }
                    break;
                case 1:
                    o->vel.vx = d.vx >> 9;
                    o->vel.vz = d.vz >> 9;

                    if (++o->modeTimer > 0x10) {
                        o->modeTimer = 0;
                        o->vel.vx = d.vx >> 6;
                        o->vel.vz = d.vz >> 6;
                        o->mode = 2;
                        Sound_PlaySE_800878D0(0x97);
                    }
                    break;
                case 2:
                    if (len <= 0x3FFFF && o->limit == 0xFFFF) {
                        o->limit = 0xF0;
                    }

                    if (++o->modeTimer >= 0x1F || len <= 0x9C3F) {
                        o->modeTimer = 10;
                        o->mode = 3;
                    }
                    break;
                case 3:
                    o->vel.vx = o->vel.vx * 15 / 16;
                    o->vel.vz = o->vel.vz * 15 / 16;

                    if (--o->modeTimer == 0) {
                        o->modeTimer = 0;
                        o->mode = 1;
                    }
                    break;
                case 4:
                    if (o->vel.dashWait != 0 && o->vel.dash == 0) {
                        if (--o->vel.dashWait == 0) {
                            r = RAND();
                            o->vel.dash = ((RAND() >> 8) & 0xF) + 0x14;
                            o->vel.vx = ((r >> 8) & 2) - 1;
                            o->vel.dashWait = ((RAND() >> 8) & 0xF) + 8;
                        }
                    }

                    if (o->vel.dash < 5) {
                        o->vel.vz += 3;
                        o->vel.vx = o->vel.vx * 3 / 4;
                    }

                    if (o->vel.dash != 0) {
                        o->vel.dash--;

                        if (o->vel.vx >= 0) {
                            o->vel.vx += 3;
                        } else {
                            o->vel.vx -= 3;
                        }

                        o->vel.vz = o->vel.vz * 3 / 4;
                    }

                    o->vel.vx = o->vel.vx < -0x20 ? -0x20 : (o->vel.vx > 0x20 ? 0x20 : o->vel.vx);
                    o->vel.vz = o->vel.vz < -0x40 ? -0x40 : (o->vel.vz > 0x40 ? 0x40 : o->vel.vz);

                    if (o->pos.vx < -0x180) {
                        o->pos.vx = -0x180;
                    }

                    if (o->pos.vx > 0xD80) {
                        o->pos.vx = 0xD80;
                    }
                    break;
                }
            }
        }

        o->timer++;
        o->cur.vx = o->pos.vx;
        o->cur.vy = o->pos.vy;
        o->cur.vz = o->pos.vz;

        if (o->state == 2) {
            if (ABS(D_800EC2A0_player.posX - o->pos.vx) < 0x200 && ABS(D_800EC2A0_player.posZ - o->pos.vz) < 0x200) {
                SpecterLand_AddHitSphere_8013D890(&o->shape, &D_80142260_bossBody, 0x50, 0x200);
            }
        }

        {
            Room46BossAnimRange *a = o->anims;
            if (a->end < ++o->animFrame) {
                o->animFrame = a->start;
            }
        }

        c = 0;

        if (o->state == 4) {
            if (o->timer & 1) {
                c = 0x141E80;
            }
        } else {
            VectorNormalSS((SVECTOR *)&o->vel, &o->dir);
        }

        SpecterLand_DrawModel_8013D63C(o, &sc, c);
    }
}
