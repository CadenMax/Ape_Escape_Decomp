#include "ctx.h"

typedef struct {
    u8 pad0[0x2C];
    u32 unk2C;
} Ent;

typedef struct {
    u32 w[8];
} Blk32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 padF;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u32 unk18;
    u32 unk1C;
    Blk32 unk20;
    Ent *unk40;
    u8 state;
    u8 unk45;
    s16 timer;
} Boom;

typedef struct {
    s32 x, y, z;
    u8 padC[0x20 - 0xC];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Eff;

extern Boom D_80140900_shockwave;
extern Blk32 D_800B1C90_identityMatrix;
extern u16 D_800AE9D0_rand1;
extern s32 D_801408C4;
extern u8 D_80140394_fxScripts[];

extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Boss1_ClearLockOns_8013E8C0(void);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
extern void Effect_DrawRing_8006FA70(Boom *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void SpecterLand_Boss1_UpdateShockwave_8013D860(void) {
    SVECTOR v;
    Boom *b;
    Boom *p;
    s32 i;
    s32 j;
    s32 ang;
    s32 sw;
    s32 sh;
    u32 sc;

    b = &D_80140900_shockwave;
    if (b->state == 1) {
        if (--b->timer == 0) {
            b->state = 2;
            Sound_PlaySE_800878D0(0x8E);
            Sound_PlaySE_800878D0(0x92);
            Sound_PlaySE_800878D0(0x95);
        }
    }
    if (b->state == 2) {
        if (++b->timer >= 0x1F) {
            b->state = 3;
            b->unk45 = 1;
            b->unkE = 0x20;
            b->unk14 = 0x38E;
            b->unk16 = 0x7C2C;
            b->timer = 0;
            b->unkC = 0;
            b->unkA = 0;
            b->unk18 = 0x3F2F0008;
            b->unk1C = 0x909090;
            b->unk20 = D_800B1C90_identityMatrix;
            Camera_Shake_80048A20(1);
            SpecterLand_Boss1_ClearLockOns_8013E8C0();
            D_801408C4 = 0x3C;
            Sound_PlaySE_800878D0(0x94);
            Sound_PlaySE_800878D0(0x95);
        } else {
            for (j = 0; j < 4; j++) {
                v.vx = (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 4;
                v.vy = -0x3800;
                v.vz = 0x10B8;
                Effect_SpawnFrom_8006974C(j / 2 + 0xC9, &v, D_80140394_fxScripts, 0);
            }
            Camera_Shake_80048A20(0);
        }
    }
    if (b->state == 3) {
        b->unk8 = -0x200;
        b->unk10 = b->timer * 96 + 0x100 + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2;
        b->unk12 = b->timer * 96 + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2;
        b->unk20 = D_800B1C90_identityMatrix;
        b->unk1C += 0xFFFDFDFE;
        p = b;
        if (b->unk40 != 0 && (b->unk40->unk2C >> 28) == 6) {
            b->unk45 = 0;
        } else if (b->unk45 != 0) {
            b->unk40 = (Ent *)Collision_AllocShape_80072280();
            if (b->unk40 != 0) {
                s16 d = p->unk10 - p->unk12;
                ((Eff *)b->unk40)->x = p->x;
                ((Eff *)b->unk40)->y = p->y - 0x80;
                ((Eff *)b->unk40)->z = p->z;
                ((Eff *)b->unk40)->unk20 = p->unk10;
                ((Eff *)b->unk40)->unk22 = abs(d);
                ((Eff *)b->unk40)->unk24 = 0x201;
                ((Eff *)b->unk40)->unk26 = 0x200;
                Collision_Set_80071EA4(0x10, (Eff *)b->unk40, 0);
            }
        }
        Effect_DrawRing_8006FA70(p);
        sw = p->unk10;
        sh = p->unk12;
        sc = p->unk1C;
        p->unk10 += (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2 - 0x100;
        p->unk1C = (p->unk1C & 0xFEFEFE) >> 1;
        p->unk12 += (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2 - 0x100;
        Effect_DrawRing_8006FA70(p);
        p->unk10 = sw;
        p->unk12 = sh;
        p->unk1C = sc;
        ang = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xFF) * 8 + 0x800;
        for (i = 0; i < 8; i++) {
            v.vx = (func_8002FC40(ang) * p->unk10) >> 12;
            v.vy = -0x3680;
            v.vz = ((func_8002FB70(ang) * p->unk10) >> 12) + 0x12B8;
            Effect_SpawnFrom_8006974C(i / 4 + 0xC9, &v, D_80140394_fxScripts, 0);
        }
        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F) == 0) {
            Sound_PlaySE_800878D0(0x95);
            Camera_Shake_80048A20(0);
        }
        if (++b->timer >= 0x29) {
            b->state = 0;
        }
    }
}
