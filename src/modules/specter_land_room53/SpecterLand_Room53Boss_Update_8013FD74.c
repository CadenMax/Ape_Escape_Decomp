#include "ctx.h"
#include "room53boss.h"
#include "player.h"

//  ldv0 / stsxy through $t4 ($12) loaded with a constant scratchpad address.
// The li is its own statement so the compiler can schedule the preceding
// load above it; no "$12" clobber, which would keep $t4 out of the later
// mult result the original allocates there. Local, gte_extra.h style.
#define gte_li12( a ) __asm__ volatile ( \
        "li     $12, %0"                 \
        : : "i"( a ) )

#define gte_ldv0_12( ) __asm__ volatile ( \
        "lwc2   $0, 0( $12 );"            \
        "lwc2   $1, 4( $12 )" )

#define gte_stsxy_li( a ) __asm__ volatile ( \
        "li     $12, %0;"                    \
        "swc2   $14, 0( $12 )"               \
        : : "i"( a ) : "memory" )

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Obj24;

typedef struct {
    u8 pad0[0x20];
    SVECTOR v;
    u8 pad28[4];
    s32 sxy;
} Scr;

extern Room53BossCtl D_801408C0_bossCtl;
extern Room53BossPart D_80140470_bossParts;
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7E_zako0Status;
extern SVECTOR D_801408EC_zapPoint;

extern void SpecterLand_Room53Boss_UpdateDormant_8013FC8C(void);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 SquareRoot0(s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void SpecterLand_Room53Boss_StartLockOn_8013E8E4(void);
extern Obj24 *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void SpecterLand_Room53Boss_ClearLockOns_8013E8C0(void);
extern void SpecterLand_Room53Boss_KnockbackPlayer_8013F694(Room53BossPart *, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Room53Boss_RumbleStrong_8013D000(void);
extern void SpecterLand_Room53Boss_SpawnZap_8013E500(SVECTOR *, void *, s32, s32, s32);
extern void SpecterLand_Room53Boss_UpdatePlayerKnockback_8013F520(void);
extern void SpecterLand_Room53Boss_UpdateLockOns_8013E97C(void);
extern void SpecterLand_Room53Boss_UpdateMissiles_8013DEEC(void);
extern void SpecterLand_Room53Boss_DrawZaps_8013E650(void);
extern void SpecterLand_Room53Boss_UpdateShockwave_8013D860(void);
extern void SpecterLand_Room53Boss_DrawReadout_8013F848(void);
extern void SpecterLand_Room53Boss_DrawHud_8013EE04(void);

// When hp reaches 0 (6 counted hits) it sets D_800E6A7E_zako0Status (zako slot 0 status) = 1, which Mechanism_BossTriggerUpdate waits for, and goes dormant again. Spike is kept inside radius 0xF00 of (0, 0x1000).
void SpecterLand_Room53Boss_Update_8013FD74(void) {
    Scr *scr = (Scr *)0x1F800000;
    Room53BossPart *obj = &D_80140470_bossParts;
    Room53BossCtl *b = &D_801408C0_bossCtl;
    SVECTOR v;
    SVECTOR w;
    Obj24 *o;
    s32 k;
    s16 sx;
    s32 sy;
    s32 t;
    s32 i;
    s16 tx;

    if (b->dormant != 0) {
        SpecterLand_Room53Boss_UpdateDormant_8013FC8C();
        return;
    }

    v.vx = D_800EC2A0_player.posX;
    v.vy = 0;
    v.vz = D_800EC2A0_player.posZ - 0x1000;

    if (VectorNormalSS(&v, &v) > 0xE10000) {
        D_800EC2A0_player.posX = (v.vx * 15) >> 4;
        D_800EC2A0_player.posZ = ((v.vz * 15) >> 4) + 0x1000;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    tx = D_800EC2A0_player.posX;
    gte_li12(0x1F800020);
    scr->v.vx = tx;
    scr->v.vy = D_800EC2A0_player.posY - 0x80;
    scr->v.vz = D_800EC2A0_player.posZ;
    gte_ldv0_12();
    gte_rtps();
    gte_stsxy_li(0x1F80002C);
    sx = scr->sxy;
    b->spikeSX = sx;
    sy = scr->sxy >> 16;
    b->spikeSY = sy;
    if (b->lockOnWait == 0 && b->spikeSX > 0xA0 && b->spikeSX < 0xE0 && b->spikeSY > 0x68 && b->spikeSY < 0x98 && D_800EC2A0_player.posZ > 0) {
        SpecterLand_Room53Boss_StartLockOn_8013E8E4();
        b->lockOnWait = 0xF;
    }

    if ((obj->contact >> 28) == 0xB && D_801408C0_bossCtl.hitTimer == 0) {
        o = Collision_GetShape_800721D0(*(u16 *)&obj->contact & 0xFFF);
        k = Collision_GetType_80072214(*(u16 *)&obj->contact & 0xFFF);
        if ((o->unk24 & 0xFF00) != 0xD00 && (o->unk24 & 0xFF00) != 0xF00 && k != 2) {
            D_801408C0_bossCtl.hitTimer = 0x20;
            SpecterLand_Room53Boss_ClearLockOns_8013E8C0();

            if ((o->unk24 & 0xFF00) != 0xE00) {
                SpecterLand_Room53Boss_KnockbackPlayer_8013F694(obj, 0xC);
            }

            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x79);
            SpecterLand_Room53Boss_RumbleStrong_8013D000();

            if (--D_801408C0_bossCtl.hp == 0) {
                D_800E6A7E_zako0Status = 1;
                D_801408C0_bossCtl.dormant = 1;
            }
        }
    }

    D_801408C0_bossCtl.frame++;

    if (D_801408C0_bossCtl.lockOnWait != 0) {
        D_801408C0_bossCtl.lockOnWait--;
    }

    if (D_801408C0_bossCtl.recoil != 0) {
        D_801408C0_bossCtl.recoil = D_801408C0_bossCtl.recoil * 7 / 8;
    }

    D_801408C0_bossCtl.roll = 0;

    if (D_801408C0_bossCtl.hitTimer != 0) {
        D_801408C0_bossCtl.hitTimer--;
    }

    if (D_801408C0_bossCtl.hitTimer > 0x10) {
        t = D_801408C0_bossCtl.hitTimer - 0x14;
        D_801408C0_bossCtl.roll = t * ((t & 2) - 1);
    }

    v.vx = D_800EC2A0_player.posX - obj->posX;
    v.vy = 0;
    v.vz = D_800EC2A0_player.posZ - obj->posZ;
    VectorNormalSS(&v, &v);
    D_801408C0_bossCtl.muzzle.vy = obj->posY + D_801408C0_bossCtl.eyeOfs;
    w.vx = D_800EC2A0_player.posX - obj->posX;
    w.vy = 0;
    w.vz = D_800EC2A0_player.posZ - obj->posZ;
    D_801408C0_bossCtl.muzzle.vx = obj->posX + v.vx / 22;
    D_801408C0_bossCtl.muzzle.vz = obj->posZ + v.vz / 22;
    D_801408C0_bossCtl.dist = SquareRoot0(w.vx * w.vx + w.vz * w.vz);
    if (D_801408C0_bossCtl.knockTimer == 0 && D_801408C0_bossCtl.dist < 0x300) {
        SpecterLand_Room53Boss_KnockbackPlayer_8013F694(obj, 0x18);
        SpecterLand_Room53Boss_ClearLockOns_8013E8C0();
        Camera_Shake_80048A20(0);
        w.vy = 0;
        w.vx = obj->posX - 0x800;
        w.vz = obj->posZ - 0x384;

        for (i = 0; i < 6; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            w.vy = obj->posY - ((D_800AE9D0_rand1 >> 5) & 0x7F8) - 0x100;
            SpecterLand_Room53Boss_SpawnZap_8013E500(&w, &D_801408EC_zapPoint, 1, 0x10, 0x80);
            w.vx = -w.vx;
        }
    }

    SpecterLand_Room53Boss_UpdatePlayerKnockback_8013F520();
    SpecterLand_Room53Boss_UpdateLockOns_8013E97C();
    SpecterLand_Room53Boss_UpdateMissiles_8013DEEC();
    SpecterLand_Room53Boss_DrawZaps_8013E650();
    SpecterLand_Room53Boss_UpdateShockwave_8013D860();
    SpecterLand_Room53Boss_DrawReadout_8013F848();
    SpecterLand_Room53Boss_DrawHud_8013EE04();
}
