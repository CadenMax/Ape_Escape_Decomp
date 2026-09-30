#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x2C];
    u32 unk2C;
} Ent;

typedef struct {
    u16 min;
    u16 max;
} Range;

typedef struct Obj {
    u8 pad0[0x24];
    VECTOR pos;
    u8 pad34[0x10];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[4];
    u32 unk50;
    u8 pad54[8];
    u16 frame;
    u8 pad5E[2];
    SVECTOR rot;
    u8 pad68[8];
    Ent *ent;
    SVECTOR cur;
    Range *anim;
    u8 pad80[2];
    u8 flag;
    u8 mode;
    u8 state;
    u8 timer;
    u8 limit;
    u8 delay;
    SVECTOR vel;
    s16 ang1;
    s16 ang2;
    u8 unk94;
    u8 pad95[3];
} Obj;

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
} Flags;

extern Obj D_80143AF0_drones[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern Flags D_80143EF8_bossCtl;
extern u8 D_80143718_fxScripts[];

extern void TVTower_Boss_DroneBurst_8013F838(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Collision_Set_80071EA4(s32, VECTOR *, Obj *);
extern void Target_Add_8007CDE8(SVECTOR *);
extern void Collision_Remove_80072078(VECTOR *);
extern void Target_Remove_8007CE24(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void TVTower_Boss_DropItem_8013DB04(SVECTOR *);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void TVTower_AddAttackShapeFlat_8013D500(u8 *, Obj *, s32, s16);
extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern s32 TVTower_DrawActorModel_8013E9C8(Obj *, VECTOR *, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)
#define ABS(x) ((x) < 0 ? -(x) : (x))

// Four lockable (Target_Add) flying objects with 2 hits each: the first homes on Spike, the others circle and then bounce inside x +-0x600, z -0x200..0xA00.
void TVTower_Boss_UpdateDrones_8013F8B8(void) {
    VECTOR sc;
    SVECTOR v;
    SVECTOR d;
    SVECTOR r;
    SVECTOR r2;
    Obj *o;
    s32 i;
    s32 c;
    s32 snd;
    u16 t;

    for (i = 3, o = D_80143AF0_drones; i >= 0; i--, o++) {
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
        sc.vx = 0x1000;
        sc.vy = 0x1000;
        sc.vz = 0x1000;
        if (o->state == 1) {
            TVTower_Boss_DroneBurst_8013F838(&v);
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x8F);
            o->state = 2;
            Collision_Set_80071EA4(5, &o->pos, o);
            o->unk4A = 0x200;
            o->unk48 = 1;
            o->unk44 = 0x80;
            o->unk46 = 0x80;
            Target_Add_8007CDE8(&o->cur);
        } else if (o->state == 3) {
            sc.vx = 0x1000 - o->timer * 512;
            sc.vy = o->timer * 2048 + 0x1000;
            sc.vz = 0x1000 - o->timer * 512;
            o->pos.vy += 0x40;
            if (o->timer >= 8) {
                o->state = 0;
                Collision_Remove_80072078(&o->pos);
                Target_Remove_8007CE24(&o->cur);
            }
        } else {
            o->pos.vx += o->vel.vx;
            o->pos.vy += o->vel.vy;
            o->pos.vz += o->vel.vz;
            if (o->timer > o->limit || (o->ent != 0 && (o->ent->unk2C >> 28) == 6)) {
                TVTower_Boss_DroneBurst_8013F838(&v);
                snd = 0x90;
                o->timer = 0;
                o->state = 3;
                goto play;
            }
            if (o->state == 2 && (o->unk50 >> 28) == 0xB) {
                Effect_Spawn_80069918(0x113, &v);
                if (--o->unk94 == 0) {
                    TVTower_Boss_DroneBurst_8013F838(&v);
                    o->timer = 0;
                    o->state = 3;
                    Sound_PlaySE_800878D0(0x90);
                    Sound_PlaySE_800878D0(0x6E);
                    if (D_80143EF8_bossCtl.unkD == 0 && !((RAND() >> 8) & 1)) {
                        TVTower_Boss_DropItem_8013DB04(&v);
                        D_80143EF8_bossCtl.unkD = 1;
                    }
                } else {
                    o->state = 4;
                    Effect_Spawn_80069918(0x113, &v);
                    o->vel.pad = 0x14;
                    o->vel.vx = o->pos.vx - D_800EC2A0_player.posX;
                    o->vel.vy = 0;
                    o->vel.vz = o->pos.vz - D_800EC2A0_player.posZ;
                    func_80030200(&o->vel, &o->vel);
                    o->vel.vy = -0x20;
                    o->vel.vx >>= 5;
                    o->vel.vz >>= 5;
                    snd = 0x60;
                play:
                    Sound_PlaySE_800878D0(snd);
                }
            }
            Effect_SpawnFrom_8006974C(0xD3, &v, D_80143718_fxScripts, 0);
            if (o->state == 4) {
                o->vel.vx = o->vel.vx * 7 / 8;
                o->vel.vy = o->vel.vy * 7 / 8;
                o->vel.vz = o->vel.vz * 7 / 8;
                if (--o->vel.pad == 0) {
                    o->state = 2;
                }
            } else {
                o->pos.vy += func_8002FB70(o->ang2) >> 8;
                o->ang2 = (o->ang2 + 0xE3) % 4096;
            }
            if (o->vel.pad < 2) {
                switch (o->mode) {
                case 0:
                    d.vx = D_800EC2A0_player.posX - o->pos.vx;
                    d.vy = D_800EC2A0_player.posY - o->pos.vy;
                    d.vz = D_800EC2A0_player.posZ - o->pos.vz;
                    if (func_80030200(&d, &d) > 0x100000 && o->limit == 0xFF) {
                        o->limit = 0xF0;
                    }
                    o->vel.vx = (o->vel.vx * 31 >> 5) + (d.vx >> 10);
                    o->vel.vy = (o->vel.vy * 31 >> 5) + (d.vy >> 10);
                    o->vel.vz = (o->vel.vz * 31 >> 5) + (d.vz >> 10);
                    o->vel.vx = o->vel.vx < -0x1C ? -0x1C : (o->vel.vx > 0x1C ? 0x1C : o->vel.vx);
                    o->vel.vy = o->vel.vy < -0x10 ? -0x10 : (o->vel.vy > 0x10 ? 0x10 : o->vel.vy);
                    o->vel.vz = o->vel.vz < -0x1C ? -0x1C : (o->vel.vz > 0x1C ? 0x1C : o->vel.vz);
                    if ((o->timer & 0x1F) == 0 && ((RAND() >> 8) & 1)) {
                        Sound_PlaySE_800878D0(0x96);
                    }
                    break;
                case 1:
                    o->pos.vx += func_8002FC40(o->ang1) >> 8;
                    o->pos.vy += o->vel.vy;
                    o->pos.vz += func_8002FB70(o->ang1) >> 8;
                    o->ang1 = (o->ang1 + 0x71) % 4096;
                    if (o->vel.pad == 1 || (o->pos.vz < 0xA8C && o->flag == 0)) {
                        o->flag = 1;
                        o->vel.vy = 0;
                        o->vel.vx = ((RAND() >> 8) & 0x7F) - 0x40;
                        o->vel.vz = -((RAND() >> 8) & 0x3F) - 8;
                        Sound_PlaySE_800878D0(0x96);
                    }
                    if (o->flag != 0) {
                        if (o->pos.vx < -0x600) {
                            o->pos.vx = -0x600;
                            o->vel.vx = -o->vel.vx;
                        }
                        if (o->pos.vx > 0x600) {
                            o->pos.vx = 0x600;
                            o->vel.vx = -o->vel.vx;
                        }
                        if (o->pos.vz < -0x200) {
                            o->pos.vz = -0x200;
                            o->vel.vz = -o->vel.vz;
                        }
                        if (o->pos.vz > 0xA00) {
                            o->pos.vz = 0xA00;
                            o->vel.vz = -o->vel.vz;
                        }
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
                TVTower_AddAttackShapeFlat_8013D500((u8 *)o + 0x70, o, 0x50, 0x200);
            }
        }
        if (o->unk94 == 1 && (o->timer & 3) == 0) {
            func_800A3820(&r2, 0, 8);
            t = (RAND() >> 8) + 0xFF80;
            r2.vx = o->pos.vx + t;
            r2.vy = o->pos.vy - (RAND() >> 8);
            t = (RAND() >> 8) + 0xFF80;
            r2.vz = o->pos.vz + t;
            r = r2;
            Effect_Spawn_80069918(7, &r);
            Effect_SpawnSmoke_8006D5A8(&r);
        }
        {
            Range *a = o->anim;
            if (a->max < ++o->frame) {
                o->frame = a->min;
            }
        }
        c = 0;
        if (o->unk94 == 1) {
            if (o->timer & 1) {
                c = 0x141E80;
            }
        } else if (o->vel.vx | o->vel.vy | o->vel.vz) {
            func_80030200(&o->vel, &o->rot);
        }
        TVTower_DrawActorModel_8013E9C8(o, &sc, c, 0);
        Shadow_Draw_8001F624(&o->pos, -0x1010, 0x80, 0);
    }
}
