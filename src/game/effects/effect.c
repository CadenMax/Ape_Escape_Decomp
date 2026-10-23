// effect.c: the particle effects, first part: the pool's reset, slot allocation, spawning a script or a
// composite at a position and drawing the particles, 0x80069560-0x80069C4C, Effects_Init .. Effects_Draw
// in address order. The link layout shows one original file from Effects_Init to Effect_SpawnAtPlayer
// (0x80069560-0x8006AC4C; nop padding on both sides: 2 words after Vram_AnimateTextures, 1 before
// Effect_DrawGlow at 0x8006AC50, no boundary in between; its rodata D_800A5CD0_strEffectIllegalCmd ..
// starts on a 16-byte boundary); it is split in two only because no single compiler setting of this
// build reproduces both halves: Effects_Draw needs -mhard-float (the loop-invariant hoisting pin) and
// Effects_Update the default register count. The rest is effect_tail.c. Both halves use GNU as.
#include "ctx.h"
#include "effect.h"
#include "game.h"

// A particle's position (EffectPos, include/effect.h) copied as bytes.
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 fade;                            // EffectPos.fade
    u8 unk7;
} EffectPosBytes;

// A particle as Effect_SpawnOne_8006968C fills it (EffectParticle, include/effect.h).
typedef struct {
    s8 type;                            // EffectParticle.type
    s8 mode;                            // EffectParticle.mode
    s8 unk2;
    s8 sp;                              // EffectParticle.sp
    s32 pc;                             // EffectParticle.pc
    u8 unk8[0xA];
    s8 w;                               // EffectParticle.w
    s8 h;                               // EffectParticle.h
    EffectPosBytes pos;                 // EffectParticle.pos
    u8 unk1C[6];
    s16 wait;                           // EffectParticle.wait
    u8 unk24[6];
    s16 tpage;                          // EffectParticle.tpage
    u8 unk2C[4];
    s32 color;                          // EffectParticle.color
} SpawnedParticle;

// A 3 x s16 position.
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

// A ring template of D_800B1CB4_ringTemplates (0x54 bytes).
typedef struct {
    u8 unk0[0x54];
} RingTemplate;

// An ordering table entry.
typedef struct {
    u32 addr:24;
    u32 len:8;
} OtTag;

// A POLY_FT4 packet.
typedef struct {
    OtTag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

// A particle's projected screen position and depth in the scratchpad.
typedef struct {
    u16 sx;
    s16 sy;
    u32 otz;
} ProjectedXY;

// ProjectedXY's address, kept as a pointer or an integer.
typedef union { ProjectedXY *p; u32 i; } ProjectedXYPtr;

extern EffectParticle D_800B99C0_effects[100];
extern u8 D_800BAE10_effectNext;
extern u16 D_800AE9D0_rand1;
extern RingTemplate D_800B1CB4_ringTemplates[];
extern s32 D_800B183C_effectScripts;
extern s32 D_800B1908_effectComposites;
extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;

extern void Effects_ClearPools_8006AA10(void);
extern void Player_ResetEffects_8006B83C(void);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

void Effects_Init_80069560(void) {
    s32 i;
    EffectParticle *p;

    i = 0x63;
    p = D_800B99C0_effects;
    do {
        p->type = 0;
        i--;
        p++;
    } while (i >= 0);

    D_800BAE10_effectNext = 0;
    Effects_ClearPools_8006AA10();
    Player_ResetEffects_8006B83C();
}

EffectParticle *Effect_Alloc_800695A8(void) {
    s32 i;

    for (i = 99; i >= 0; i--) {
        D_800BAE10_effectNext++;
        if (D_800BAE10_effectNext >= 100) {
            D_800BAE10_effectNext = 0;
        }

        if (D_800B99C0_effects[D_800BAE10_effectNext].type == 0) {
            return &D_800B99C0_effects[D_800BAE10_effectNext];
        }
    }

    for (i = 99; i >= 0; i--) {
        D_800BAE10_effectNext++;
        if (D_800BAE10_effectNext >= 100) {
            D_800BAE10_effectNext = 0;
        }

        if (D_800B99C0_effects[D_800BAE10_effectNext].noEvict == 0) {
            return &D_800B99C0_effects[D_800BAE10_effectNext];
        }
    }

    return &D_800B99C0_effects[0];
}

// Starts one particle script `id` (scripts[id], or scripts[id - 200] for id >= 200) at the given position in the slot Effect_Alloc_800695A8 returns (a free one, else the next one with noEvict clear, else slot 0).
void Effect_SpawnOne_8006968C(s32 id, EffectPosBytes *pos, s32 *scripts) {
    SpawnedParticle *p;

    p = (SpawnedParticle *)Effect_Alloc_800695A8();
    p->type = id;
    p->pos = *pos;

    if (id < 200) {
        p->pc = scripts[id];
    } else {
        p->pc = scripts[id - 200];
    }

    p->sp = -1;
    p->color = 0x2C000000;
    p->mode = 0;
    p->wait = 0;
    p->w = 0;
    p->h = 0;
    p->pos.fade = 0;
    p->unk2 = 0;
    p->tpage = 0x7C;
}

// Effect ids < 0x100 start one particle (Effect_SpawnOne); ids >= 0x100 are composites from table (entry
// id - 0x100, or id - 0x1C8 from 0x1C8 up): a 0-terminated list of {cmd, height offset, args}. cmd 0x32 spawns
// ring templates (Effect_SpawnRings), 0x33 a glow (Effect_SpawnGlow), any other cmd starts particle cmd
// count + random extra times.
void Effect_SpawnFrom_8006974C(s32 id, Vec3s16 *pos, void *scripts, s16 **table) {
    Vec3s16 pt;
    s16 *p;
    u16 cmd;
    s32 count;
    s32 idx;
    s32 a;
    s32 b;
    s32 c;

    if (id < 0x100) {
        Effect_SpawnOne_8006968C(id, (EffectPosBytes *)pos, scripts);
        return;
    }

    if (id < 0x1C8) {
        p = table[id - 0x100];
    } else {
        p = table[id - 0x1C8];
    }

    cmd = *p++;
    while (cmd != 0) {
        pt.x = pos->x;
        pt.y = pos->y + *p;
        pt.z = pos->z;
        p++;

        switch (cmd) {
        default:
            count = *p++;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            count += ((s32)(D_800AE9D0_rand1 >> 8) * *p++) >> 8;
            while (count > 0) {
                Effect_SpawnOne_8006968C(cmd, (EffectPosBytes *)&pt, scripts);
                count--;
            }
            break;
        case 0x32:
            idx = *p++;
            b = *p++;
            c = *p++;
            Effect_SpawnRings_800702E4(&pt, &D_800B1CB4_ringTemplates[idx], b, c, 0);
            break;
        case 0x33:
            a = *p++;
            b = *p++;
            c = *p++;
            Effect_SpawnGlow_8006EDD8(&pt, a, b, c);
            break;
        }

        cmd = *p++;
    }
}

// Spawns effect `a` at position `b` with the default script tables D_800B183C_effectScripts / D_800B1908_effectComposites (311 call sites in 172 files).
void Effect_Spawn_80069918(int a, int b) {
    Effect_SpawnFrom_8006974C(a, (Vec3s16 *)b, &D_800B183C_effectScripts, (s16 **)&D_800B1908_effectComposites);
}

void Effect_SpawnXYZ_80069944(int a0, s16 a1, s16 a2, s16 a3) {
    Vec3s16 local;
    local.x = a1;
    local.y = a2;
    local.z = a3;
    Effect_SpawnFrom_8006974C(a0, &local, &D_800B183C_effectScripts, (s16 **)&D_800B1908_effectComposites);
}

#define scr (sp.p)

void Effects_Draw_80069980(void) {
    ProjectedXYPtr sp = { (ProjectedXY *)0x1F800000 };
    EffectParticle *e;
    PolyFT4 *p;
    OtTag *ot;
    s32 i;
    u16 sx;
    s32 sy;
    s16 y;
    u32 w;
    s32 h;
    s16 x0;
    s16 y0;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    i = 99;
    e = D_800B99C0_effects;
    ot = (OtTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p = (PolyFT4 *)D_800EC410_game.prim;

    for (; i >= 0; i--, e++) {
        if (e->type == 0) {
            continue;
        }

        if (e->w == 0) {
            continue;
        }

        gte_ldv0(&e->pos);
        gte_rtps();
        gte_stsxy(scr);
        sx = scr->sx;
        sy = scr->sy;

        if ((u16)(sx + 0x20) >= 0x1C1) {
            continue;
        }

        y = sy;
        if (y < -0x20) {
            continue;
        }

        if (y > 0x120) {
            continue;
        }

        gte_stszotz(&scr->otz);

        if (scr->otz - 1 >= 0xFFF) {
            continue;
        }

        w = (e->w * 328) / scr->otz;
        h = (u32)(e->h * 23930880) / 92160 / scr->otz;
        y = 9;
        p->tag.len = y;
        p->c0 = e->color.w;
        x0 = sx - (w >> 1);
        y0 = sy - h / 2;
        p->xy0 = (y0 << 16) | (x0 & 0xFFFF);
        p->xy1 = (y0 << 16) | ((x0 + w) & 0xFFFF);
        p->xy2 = ((y0 + h) << 16) | (x0 & 0xFFFF);
        p->xy3 = ((y0 + h) << 16) | ((x0 + w) & 0xFFFF);
        p->uv0 = *(u32 *)&e->uv0;
        p->uv1 = *(u32 *)&e->uv1;
        p->uv2 = e->uv2.w;
        p->uv3 = e->uv3.w;
        p->tag.addr = ot[scr->otz].addr;
        ot[scr->otz].addr = (u32)p;
        p++;
    }

    D_800EC414_gamePrim = (u8 *)p;
}

#undef scr
