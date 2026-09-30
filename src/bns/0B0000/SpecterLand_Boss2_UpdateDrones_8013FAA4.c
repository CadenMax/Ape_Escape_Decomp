#include "ctx.h"
#include "player.h"

typedef struct {
    u16 min;
    u16 max;
} Range;

typedef struct {
    s32 a, b, c, d;
} T4;

typedef struct Obj {
    u8 pad0[0x24];
    VECTOR pos;
    u8 pad34[0x28];
    u16 frame;
    u8 pad5E[2];
    SVECTOR dir;
    u8 pad68[0xC];
    SVECTOR c74;
    SVECTOR c7C;
    SVECTOR cur;
    Range *anims;
    u16 animIdx;
    u8 state;
    u8 flag;
    SVECTOR vel;
    u16 timer;
    u8 pad9E[2];
} Obj;

extern Obj D_80144AA8_drones[];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern Player D_800EC2A0_player;
extern u8 D_80144014_blastRing[];
extern T4 T_80143C50;
extern u8 D_80144384_droneScale[];

extern void SpecterLand_Boss2_SpawnZap_8013E4D0(SVECTOR *, SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, void *);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern void SpecterLand_Boss2_SetDroneAnim_8013F75C(Obj *, s32);
extern void SpecterLand_Boss2_FireBeam_8013E81C(Obj *, s32);
extern s32 SpecterLand_Boss2_DrawPart_8013D1FC(Obj *, void *, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)
#define RAND2() (D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)

void SpecterLand_Boss2_UpdateDrones_8013FAA4(void) {
    SVECTOR v;
    T4 t;
    Obj *o;
    Range *r;
    s32 i;
    s32 k;
    s32 x;
    u8 c;

    for (i = 0, o = D_80144AA8_drones; i < 2; i++, o++) {
        o->cur.vx = o->pos.vx;
        o->cur.vy = o->pos.vy;
        o->cur.vz = o->pos.vz;
        o->frame++;
        r = (Range *)(o->animIdx * 4 + (s32)o->anims);
        if (r->max < o->frame) {
            o->frame = r->min;
        }
        switch (o->state) {
        case 0:
            break;
        case 1:
            if ((o->timer & 3) == 0) {
                v.vx = o->cur.vx + (((RAND() >> 8) - 0x80) << 3);
                v.vy = o->cur.vy - ((RAND() >> 5) & 0x7F8);
                v.vz = ((RAND() >> 5) & 0x7F8) + 0x7D2;
                SpecterLand_Boss2_SpawnZap_8013E4D0(&v, &o->cur);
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
                SpecterLand_Boss2_SpawnZap_8013E4D0(&v, &o->cur);
            }
            break;
        case 3:
        default:
            if (((RAND2() >> 8) & 0x3F) < 3) {
                o->vel.vx = ((RAND() >> 8) - 0x80) / 2;
                o->vel.vy = ((RAND() >> 8) - 0x80) / 2;
                o->vel.vz = ((RAND() >> 8) - 0x80) / 2;
            }
            o->pos.vx += o->vel.vx;
            o->pos.vy += o->vel.vy;
            o->pos.vz += o->vel.vz;
            v.vx = o->vel.pad - o->pos.vx;
            v.vy = -0x3300 - o->pos.vy;
            v.vz = 0xBD2 - o->pos.vz;
            if (func_80030200(&v, &v) > 0x4000) {
                o->pos.vx += v.vx / 128;
                o->pos.vy += v.vy / 128;
                o->pos.vz += v.vz / 128;
            }
            o->vel.vx = o->vel.vx * 63 / 64;
            o->vel.vy = o->vel.vy * 63 / 64;
            o->vel.vz = o->vel.vz * 63 / 64;
            break;
        case 4:
            if (o->flag == 0) {
                o->state = 5;
                SpecterLand_Boss2_SetDroneAnim_8013F75C(o, 1);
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
                SpecterLand_Boss2_SpawnZap_8013E4D0(&v, &o->cur);
            }
            if (o->timer == 0x50) {
                SpecterLand_Boss2_FireBeam_8013E81C(o, 1);
                o->state = 6;
                o->timer = 0;
            }
            break;
        case 6:
            if (o->timer >= 0x3C) {
                o->state = 3;
                SpecterLand_Boss2_SetDroneAnim_8013F75C(o, 0);
            }
            break;
        }
        if ((u8)(o->state - 4) < 2) {
            v.vx = D_800EC2A0_player.posX - o->pos.vx;
            v.vy = -0x3320 - o->pos.vy;
            v.vz = D_800EC2A0_player.posZ - o->pos.vz;
            func_80030200(&v, &v);
            o->pos.vx += v.vx / 256;
            o->pos.vy += v.vy / 256;
            o->pos.vz += v.vz / 256;
        }
        v.vx = o->pos.vx - o->vel.pad;
        v.vy = o->pos.vy + 0x3300;
        v.vz = o->pos.vz - 0xBD2;
        if (func_80030200(&v, &v) > 0x15F900) {
            o->pos.vx = o->vel.pad + (v.vx * 75 >> 8);
            o->pos.vy = (v.vy * 75 >> 8) - 0x3300;
            o->pos.vz = (v.vz * 75 >> 8) + 0xBD2;
        }
        if (o->pos.vy > -0x3080) {
            o->pos.vy = -0x3080;
        }
        if (o->state != 6) {
            o->dir.vx = D_800EC2A0_player.posX - o->pos.vx;
            o->dir.vy = D_800EC2A0_player.posY - o->pos.vy;
            o->dir.vz = D_800EC2A0_player.posZ - o->pos.vz;
            func_80030200(&o->dir, &o->dir);
            o->c74.vx = o->pos.vx;
            o->c74.vy = o->pos.vy;
            o->c74.vz = o->pos.vz;
            o->c7C.vx = o->pos.vx + o->dir.vx / 64;
            o->c7C.vy = o->pos.vy + o->dir.vy / 64;
            o->c7C.vz = o->pos.vz + o->dir.vz / 64;
        }
        switch (o->state) {
        case 0:
        case 1:
            break;
        default:
            o->flag = SpecterLand_Boss2_DrawPart_8013D1FC(o, D_80144384_droneScale, 0);
            Shadow_Draw_8001F624(&o->pos, -0x3010, 0x80, 0);
            break;
        case 2:
            c = (o->timer & 1) * 255;
            t = T_80143C50;
            if (o->timer < 8) {
                t.a = o->timer * 16;
                t.b = (8 - o->timer) * 4096 + 0x1000;
                t.c = 0x1000;
            }
            SpecterLand_Boss2_DrawPart_8013D1FC(o, &t, ((u8)~c << 16) | c);
            break;
        }
        o->timer++;
    }
}
