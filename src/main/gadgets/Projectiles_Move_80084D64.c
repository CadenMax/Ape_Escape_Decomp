#include "ctx.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    u32 unk2C;
} Unk8005815CSub;

typedef struct Unk84D64 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
    s32 unk8;
    Unk8005815CSub *unkC;
    Vec8 *unk10;
    Vec8 unk14;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
} Unk84D64;

typedef struct Scratch3D4 {
    u8 unk0[0xA];
    u16 unkA;
    u8 unkC[4];
    u16 unk10;
} Scratch3D4;

extern Unk84D64 D_800F5440_projectiles[32];
extern u8 D_800B1C58_stripTextures[];

extern void Projectile_End_80084C90(Unk84D64 *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void func_80030200(void *, void *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern void Effect_DrawStrip_8006F430(Vec8 *, s32, u8 *, s32);

void Projectiles_Move_80084D64(void) {
    Vec8 splash;
    Vec8 tmp;
    Vec8 trailEnd;
    Vec8 prevPos;
    Scratch3D4 *sc;
    Unk84D64 *p;
    Vec8 *pos;
    s32 i;
    s32 type;
    s32 mode;
    s32 kind;
    u16 res;

    i = 0;
    sc = (Scratch3D4 *)0x1F8003D4;
    for (; i < 32; i++) {
        p = &D_800F5440_projectiles[i];
        if (p->unk0 == 0) {
            continue;
        }
        if ((u32)(p->unk0 - 1) < 2) {
            p->unk0 = 0;
            continue;
        }
        p->unk2 = p->unk2 - 1;
        if (p->unk2 == 0) {
            Projectile_End_80084C90(p, 2);
            p->unk0 = 2;
            continue;
        }
        if (p->unkC != 0) {
            type = p->unkC->unk2C >> 28;
            if (type == 6 || type == 0xB) {
                Projectile_End_80084C90(p, 0);
                continue;
            }
            if (type == 0xA) {
                mode = p->unk1 & 0x60;
                if (mode == 0) {
                    p->unk10->unk0 -= p->unk1C;
                    p->unk10->unk2 -= p->unk1E;
                    p->unk10->unk4 -= p->unk20;
                    Projectile_End_80084C90(p, 1);
                    continue;
                }
                if (p->unk1E > 0) {
                    if (mode == 0x20) {
                        p->unk1E = p->unk1E * -7 / 8;
                    } else {
                        p->unk1E = -p->unk1E / 2;
                        p->unk1C = p->unk1C / 2;
                        p->unk20 = p->unk20 / 2;
                    }
                }
                if (-p->unk22 < p->unk1E) {
                    Projectile_End_80084C90(p, 1);
                    continue;
                }
                if (p->unk1E < -0x14) {
                    Sound_PlaySE_800878D0(0x51);
                    Effect_Spawn_80069918(4, p->unk10);
                }
            }
        }
        pos = p->unk10;
        res = Room_AreaAt_80079858(pos->unk0, pos->unk2, pos->unk4);
        kind = res >> 12;
        if (kind == 1 && (p->unk28 >> 12) != kind) {
            func_800A3820(&tmp, 0, 8);
            tmp.unk0 = pos->unk0;
            tmp.unk2 = sc->unkA - sc->unk10;
            tmp.unk4 = pos->unk4;
            splash = tmp;
            Effect_Spawn_80069918(0x100, &splash);
            p->unk1C = p->unk1C / 2;
            p->unk1E = p->unk1E / 2;
            p->unk20 = p->unk20 / 2;
            Sound_PlaySE_800878D0(0x72);
        }
        p->unk28 = res;
        switch (p->unk1 & 0xF) {
        case 0:
        default:
            pos->unk0 += p->unk1C;
            pos->unk2 += p->unk1E;
            pos->unk4 += p->unk20;
            break;
        case 1:
            pos->unk0 += p->unk1C;
            pos->unk2 += p->unk1E;
            pos->unk4 += p->unk20;
            p->unk1E += p->unk22;
            break;
        }
        p->unk14.unk0 = p->unk1C;
        p->unk14.unk2 = p->unk1E;
        p->unk14.unk4 = p->unk20;
        func_80030200(&p->unk14, &p->unk14);
        p->unkC = Collision_AllocShape_80072280();
        if (p->unkC != 0) {
            p->unkC->unk18 = p->unk14;
            p->unkC->unk0 = pos->unk0;
            p->unkC->unk4 = pos->unk2;
            p->unkC->unk8 = pos->unk4;
            p->unkC->unk20 = p->unk30;
            p->unkC->unk24 = p->unk2A;
            p->unkC->unk26 = p->unk2C;
            Collision_Set_80071EA4(7, p->unkC, p->unk8);
        }
        if (p->unk1 & 0x10) {
            prevPos = *pos;
            func_80030200(&p->unk1C, &trailEnd);
            trailEnd.unk0 = pos->unk0 + ((-trailEnd.unk0 * p->unk25) >> 8);
            trailEnd.unk2 = pos->unk2 + ((-trailEnd.unk2 * p->unk25) >> 8);
            trailEnd.unk4 = pos->unk4 + ((-trailEnd.unk4 * p->unk25) >> 8);
            Effect_DrawStrip_8006F430(&trailEnd, 2, &D_800B1C58_stripTextures[p->unk23 * 8], p->unk24);
        }
    }
}
