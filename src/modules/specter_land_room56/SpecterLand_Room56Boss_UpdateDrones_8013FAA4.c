#include "ctx.h"
#include "room56boss.h"
#include "player.h"

typedef struct {
    s32 a, b, c, d;
} T4;

extern Room56BossDrone D_80144AA8_drones[];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern Player D_800EC2A0_player;
extern u8 D_80144014_blastRing[];
extern T4 T_80143C50;
extern u8 D_80144384_droneScale[];

extern void SpecterLand_Room56Boss_SpawnZap_8013E4D0(SVECTOR *, SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, void *);
extern void Sound_PlaySE_800878D0(s32);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern void SpecterLand_Room56Boss_SetDroneAnim_8013F75C(Room56BossDrone *, s32);
extern void SpecterLand_Room56Boss_FireBeam_8013E81C(Room56BossDrone *, s32);
extern s32 SpecterLand_Room56Boss_DrawPart_8013D1FC(Room56BossDrone *, void *, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)
#define RAND2() (D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)

void SpecterLand_Room56Boss_UpdateDrones_8013FAA4(void) {
    SVECTOR v;
    T4 t;
    Room56BossDrone *o;
    Room56BossAnimRange *r;
    s32 i;
    s32 k;
    s32 x;
    u8 c;

    for (i = 0, o = D_80144AA8_drones; i < 2; i++, o++) {
        o->cur.vx = o->posX;
        o->cur.vy = o->posY;
        o->cur.vz = o->posZ;
        o->animFrame++;
        r = (Room56BossAnimRange *)(o->animIdx * 4 + (s32)o->anims);
        if (r->end < o->animFrame) {
            o->animFrame = r->start;
        }

        switch (o->state) {
        case 0:
            break;
        case 1:
            if ((o->timer & 3) == 0) {
                v.vx = o->cur.vx + (((RAND() >> 8) - 0x80) << 3);
                v.vy = o->cur.vy - ((RAND() >> 5) & 0x7F8);
                v.vz = ((RAND() >> 5) & 0x7F8) + 0x7D2;
                SpecterLand_Room56Boss_SpawnZap_8013E4D0(&v, &o->cur);
            }

            if ((o->timer & 7) == 0) {
                Effect_Spawn_80069918(0x112, &o->cur);
            }

            if (o->timer >= 9) {
                for (k = 0x14; k > 0; k--) {
                    Effect_Spawn_80069918(6, &o->cur);
                }

                Effect_Spawn_80069918(0x112, &o->cur);
                Effect_SpawnRings_800702E4(&o->cur, D_80144014_blastRing, 1, 0, &o->dir);
                o->state = 2;
                o->timer = 0;
                Sound_PlaySE_800878D0(0x74);
            }
            break;
        case 2:
            if ((o->timer & 3) == 0) {
                Sound_PlaySE_800878D0(0x5B);
            }

            if (o->timer >= 0x1F) {
                o->state = 3;
                o->vel.pad = i * 0xC58 - 0x62C;
                Sound_PlaySE_800878D0(0x2E);
            }

            if (o->timer < 0x14 && (o->timer & 3) == 0) {
                v.vx = o->cur.vx + (((RAND() >> 8) - 0x80) << 1);
                v.vy = o->cur.vy - (((RAND() >> 8) - 0x80) << 1);
                v.vz = ((RAND() >> 7) & 0x1FE) + 0xAD2;
                SpecterLand_Room56Boss_SpawnZap_8013E4D0(&v, &o->cur);
            }
            break;
        case 3:
        default:
            if (((RAND2() >> 8) & 0x3F) < 3) {
                o->vel.vx = ((RAND() >> 8) - 0x80) / 2;
                o->vel.vy = ((RAND() >> 8) - 0x80) / 2;
                o->vel.vz = ((RAND() >> 8) - 0x80) / 2;
            }

            o->posX += o->vel.vx;
            o->posY += o->vel.vy;
            o->posZ += o->vel.vz;
            v.vx = o->vel.pad - o->posX;
            v.vy = -0x3300 - o->posY;
            v.vz = 0xBD2 - o->posZ;

            if (VectorNormalSS(&v, &v) > 0x4000) {
                o->posX += v.vx / 128;
                o->posY += v.vy / 128;
                o->posZ += v.vz / 128;
            }

            o->vel.vx = o->vel.vx * 63 / 64;
            o->vel.vy = o->vel.vy * 63 / 64;
            o->vel.vz = o->vel.vz * 63 / 64;
            break;
        case 4:
            if (o->culled == 0) {
                o->state = 5;
                SpecterLand_Room56Boss_SetDroneAnim_8013F75C(o, 1);
                o->timer = 0;
            }
            break;
        case 5:
            if (o->timer < 0x46 && ((RAND() >> 8) & 3) == 0) {
                Sound_PlaySE_800878D0(0x5B);
            }

            if (o->timer < 0x50 && (o->timer & 3) == 0) {
                v.vx = o->cur.vx + (((RAND() >> 8) - 0x80) << 1);
                v.vy = o->cur.vy - (((RAND() >> 8) - 0x80) << 1);
                v.vz = ((RAND() >> 7) & 0x1FE) + 0xAD2;
                SpecterLand_Room56Boss_SpawnZap_8013E4D0(&v, &o->cur);
            }

            if (o->timer == 0x50) {
                SpecterLand_Room56Boss_FireBeam_8013E81C(o, 1);
                o->state = 6;
                o->timer = 0;
            }
            break;
        case 6:
            if (o->timer >= 0x3C) {
                o->state = 3;
                SpecterLand_Room56Boss_SetDroneAnim_8013F75C(o, 0);
            }
            break;
        }

        if ((u8)(o->state - 4) < 2) {
            v.vx = D_800EC2A0_player.posX - o->posX;
            v.vy = -0x3320 - o->posY;
            v.vz = D_800EC2A0_player.posZ - o->posZ;
            VectorNormalSS(&v, &v);
            o->posX += v.vx / 256;
            o->posY += v.vy / 256;
            o->posZ += v.vz / 256;
        }

        v.vx = o->posX - o->vel.pad;
        v.vy = o->posY + 0x3300;
        v.vz = o->posZ - 0xBD2;

        if (VectorNormalSS(&v, &v) > 0x15F900) {
            o->posX = o->vel.pad + (v.vx * 75 >> 8);
            o->posY = (v.vy * 75 >> 8) - 0x3300;
            o->posZ = (v.vz * 75 >> 8) + 0xBD2;
        }

        if (o->posY > -0x3080) {
            o->posY = -0x3080;
        }

        if (o->state != 6) {
            o->dir.vx = D_800EC2A0_player.posX - o->posX;
            o->dir.vy = D_800EC2A0_player.posY - o->posY;
            o->dir.vz = D_800EC2A0_player.posZ - o->posZ;
            VectorNormalSS(&o->dir, &o->dir);
            o->base.vx = o->posX;
            o->base.vy = o->posY;
            o->base.vz = o->posZ;
            o->tip.vx = o->posX + o->dir.vx / 64;
            o->tip.vy = o->posY + o->dir.vy / 64;
            o->tip.vz = o->posZ + o->dir.vz / 64;
        }

        switch (o->state) {
        case 0:
        case 1:
            break;
        default:
            o->culled = SpecterLand_Room56Boss_DrawPart_8013D1FC(o, D_80144384_droneScale, 0);
            Shadow_Draw_8001F624((VECTOR *)&o->posX, -0x3010, 0x80, 0);
            break;
        case 2:
            c = (o->timer & 1) * 255;
            t = T_80143C50;

            if (o->timer < 8) {
                t.a = o->timer * 16;
                t.b = (8 - o->timer) * 4096 + 0x1000;
                t.c = 0x1000;
            }

            SpecterLand_Room56Boss_DrawPart_8013D1FC(o, &t, ((u8)~c << 16) | c);
            break;
        }

        o->timer++;
    }
}
