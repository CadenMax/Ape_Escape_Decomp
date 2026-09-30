#include "ctx.h"
#include "player.h"

/* ldv0 / stsxy through $t4 ($12) loaded with a constant scratchpad address.
 * The li is its own statement so the compiler can schedule the preceding
 * load above it; no "$12" clobber, which would keep $t4 out of the later
 * mult result the original allocates there. Local, gte_extra.h style. */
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
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x20];
    union {
        u32 w;
        u16 h;
    } unk50;
} Actor;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Obj24;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[8];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[0xA];
    s32 unk34;
    s16 unk38;
    u8 unk3A;
    u8 unk3B;
} StructB;

typedef struct {
    u8 pad0[0x20];
    SVECTOR v;
    u8 pad28[4];
    s32 sxy;
} Scr;

extern StructB D_801408C0_bossCtl;
extern Actor D_80140470_bossParts;
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7E_zako0Status;
extern u8 D_801408EC_zapPoint[];

extern void SpecterLand_Boss1_UpdateDormant_8013FC8C(void);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_800303E0(s32);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void SpecterLand_Boss1_StartLockOn_8013E8E4(void);
extern Obj24 *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void SpecterLand_Boss1_ClearLockOns_8013E8C0(void);
extern void SpecterLand_Boss1_KnockbackPlayer_8013F694(Actor *, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Boss1_RumbleStrong_8013D000(void);
extern void SpecterLand_Boss1_SpawnZap_8013E500(SVECTOR *, void *, s32, s32, s32);
extern void SpecterLand_Boss1_UpdatePlayerKnockback_8013F520(void);
extern void SpecterLand_Boss1_UpdateLockOns_8013E97C(void);
extern void SpecterLand_Boss1_UpdateMissiles_8013DEEC(void);
extern void SpecterLand_Boss1_DrawZaps_8013E650(void);
extern void SpecterLand_Boss1_UpdateShockwave_8013D860(void);
extern void SpecterLand_Boss1_DrawReadout_8013F848(void);
extern void SpecterLand_Boss1_DrawHud_8013EE04(void);

// // Defeat sets D_800E6A7E_zako0Status (zako slot 0 unk5E = 1), which Gimmick_BossTriggerUpdate waits for. Spike is kept inside radius 0xF00 of (0, 0x1000).
void SpecterLand_Boss1_Update_8013FD74(void) {
    Scr *scr = (Scr *)0x1F800000;
    Actor *obj = &D_80140470_bossParts;
    StructB *b = &D_801408C0_bossCtl;
    SVECTOR v;
    SVECTOR w;
    Obj24 *o;
    s32 k;
    s16 sx;
    s32 sy;
    s32 t;
    s32 i;
    s16 tx;

    if (b->unk3A != 0) {
        SpecterLand_Boss1_UpdateDormant_8013FC8C();
        return;
    }
    v.vx = D_800EC2A0_player.posX;
    v.vy = 0;
    v.vz = D_800EC2A0_player.posZ - 0x1000;
    if (func_80030200(&v, &v) > 0xE10000) {
        D_800EC2A0_player.posX = (v.vx * 15) >> 4;
        D_800EC2A0_player.posZ = ((v.vz * 15) >> 4) + 0x1000;
    }
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    tx = D_800EC2A0_player.posX;
    gte_li12(0x1F800020);
    scr->v.vx = tx;
    scr->v.vy = D_800EC2A0_player.posY - 0x80;
    scr->v.vz = D_800EC2A0_player.posZ;
    gte_ldv0_12();
    gte_rtps();
    gte_stsxy_li(0x1F80002C);
    sx = scr->sxy;
    b->unk14 = sx;
    sy = scr->sxy >> 16;
    b->unk16 = sy;
    if (b->unk4 == 0 && b->unk14 > 0xA0 && b->unk14 < 0xE0 && b->unk16 > 0x68 && b->unk16 < 0x98 && D_800EC2A0_player.posZ > 0) {
        SpecterLand_Boss1_StartLockOn_8013E8E4();
        b->unk4 = 0xF;
    }
    if ((obj->unk50.w >> 28) == 0xB && D_801408C0_bossCtl.unkC == 0) {
        o = Collision_GetShape_800721D0(obj->unk50.h & 0xFFF);
        k = Collision_GetType_80072214(obj->unk50.h & 0xFFF);
        if ((o->unk24 & 0xFF00) != 0xD00 && (o->unk24 & 0xFF00) != 0xF00 && k != 2) {
            D_801408C0_bossCtl.unkC = 0x20;
            SpecterLand_Boss1_ClearLockOns_8013E8C0();
            if ((o->unk24 & 0xFF00) != 0xE00) {
                SpecterLand_Boss1_KnockbackPlayer_8013F694(obj, 0xC);
            }
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x79);
            SpecterLand_Boss1_RumbleStrong_8013D000();
            if (--D_801408C0_bossCtl.unk3B == 0) {
                D_800E6A7E_zako0Status = 1;
                D_801408C0_bossCtl.unk3A = 1;
            }
        }
    }
    D_801408C0_bossCtl.unk0++;
    if (D_801408C0_bossCtl.unk4 != 0) {
        D_801408C0_bossCtl.unk4--;
    }
    if (D_801408C0_bossCtl.unk18 != 0) {
        D_801408C0_bossCtl.unk18 = D_801408C0_bossCtl.unk18 * 7 / 8;
    }
    D_801408C0_bossCtl.unk10 = 0;
    if (D_801408C0_bossCtl.unkC != 0) {
        D_801408C0_bossCtl.unkC--;
    }
    if (D_801408C0_bossCtl.unkC > 0x10) {
        t = D_801408C0_bossCtl.unkC - 0x14;
        D_801408C0_bossCtl.unk10 = t * ((t & 2) - 1);
    }
    v.vx = D_800EC2A0_player.posX - obj->x;
    v.vy = 0;
    v.vz = D_800EC2A0_player.posZ - obj->z;
    func_80030200(&v, &v);
    D_801408C0_bossCtl.unk26 = obj->y + D_801408C0_bossCtl.unk38;
    w.vx = D_800EC2A0_player.posX - obj->x;
    w.vy = 0;
    w.vz = D_800EC2A0_player.posZ - obj->z;
    D_801408C0_bossCtl.unk24 = obj->x + v.vx / 22;
    D_801408C0_bossCtl.unk28 = obj->z + v.vz / 22;
    D_801408C0_bossCtl.unk34 = func_800303E0(w.vx * w.vx + w.vz * w.vz);
    if (D_801408C0_bossCtl.unk1A == 0 && D_801408C0_bossCtl.unk34 < 0x300) {
        SpecterLand_Boss1_KnockbackPlayer_8013F694(obj, 0x18);
        SpecterLand_Boss1_ClearLockOns_8013E8C0();
        Camera_Shake_80048A20(0);
        w.vy = 0;
        w.vx = obj->x - 0x800;
        w.vz = obj->z - 0x384;
        for (i = 0; i < 6; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            w.vy = obj->y - ((D_800AE9D0_rand1 >> 5) & 0x7F8) - 0x100;
            SpecterLand_Boss1_SpawnZap_8013E500(&w, D_801408EC_zapPoint, 1, 0x10, 0x80);
            w.vx = -w.vx;
        }
    }
    SpecterLand_Boss1_UpdatePlayerKnockback_8013F520();
    SpecterLand_Boss1_UpdateLockOns_8013E97C();
    SpecterLand_Boss1_UpdateMissiles_8013DEEC();
    SpecterLand_Boss1_DrawZaps_8013E650();
    SpecterLand_Boss1_UpdateShockwave_8013D860();
    SpecterLand_Boss1_DrawReadout_8013F848();
    SpecterLand_Boss1_DrawHud_8013EE04();
}
