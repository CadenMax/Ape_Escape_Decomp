// effect.c: the particle effects: the pool's reset, slot allocation, spawning a script or a composite at
// a position, drawing the particles, stepping the particle scripts, the effect pools' clear and update,
// breaking an object into debris and spawning at the player, 0x80069560-0x8006AC4C, Effects_Init ..
// Effect_SpawnAtPlayer in address order. One of the developers' original files, recovered from the link
// layout (nop padding on both sides: 2 words after Vram_AnimateTextures, 1 before Effect_DrawGlow at
// 0x8006AC50, no boundary in between; its rodata D_800A5CD0_strEffectIllegalCmd .. starts on a 16-byte
// boundary). It builds in two parts, because no single compiler setting of this build reproduces the
// whole file: Effects_Draw needs -mhard-float (the loop-invariant hoisting pin) and from Effects_Update
// on the functions need the default register count (2.8.1 -O2 -G0). Both parts use GNU as.
#include "ctx.h"
#include "effect.h"
#include "game.h"
#include "player.h"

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

// ---- Particle scripts, pools and debris -----------------------------------
extern u16 D_800AE9D2_rand2;
extern Player D_800EC2A0_player;
extern SVECTOR D_800B4E40_playerFootPoint;
extern SVECTOR D_800B4E48_playerBodyPoint;
extern s16 D_800B4E50_waterSurfaceY;
extern char D_800A5CD0_strEffectIllegalCmd[];
extern char D_800A5CF0_strFmtDSpace[];
extern char D_800A5CF4_strNewline[];
extern char D_800A5CF8_strEffectLoopDepth[];
extern u8 D_800B1F00_waterSurfaceRing[];
extern u8 D_800B1C58_stripTextures[];

extern void printf();
extern void memset(void *, s32, s32);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_SpawnDebris_80071180(void *arg0, s32 arg1);

#define RAND(n) ((u16)((((seed = seed * 5 + 1) & 0xFFFF) >> 8) * (n) >> 8))
#define RANDS(n) ((((seed = seed * 5 + 1) & 0xFFFF) >> 8) * (n) >> 8)

// Per-frame effects update (called by Game_InGame on non-exit frames, GalaxyMonkey's Play / HowTo and the cutscene players): anchors
// D_800B4E40_playerFootPoint / D_800B4E48_playerBodyPoint at Spike's position and 0x80 above, draws the particles
// (Effects_Draw_80069980), then steps each of the 100 particles in
// D_800B99C0_effects through its bytecode (waits, random waits, loops, ...). A
// bad opcode prints "Type[%d] Illegal command...", too-deep loops "*** type[%d]
// LoopDepth error!! (cmd: %d)".
void Effects_Update_80069C4C(void) {
    SVECTOR s18;
    SVECTOR s20;
    SVECTOR s28;
    SVECTOR s30;
    SVECTOR s38;
    u16 seed;
    s32 i;
    s32 run;
    s16 *pc;
    EffectParticle *p;
    s32 k;
    s32 a35;
    s32 a30;
    s32 a31;
    s32 a32;
    s32 a38;
    s32 a40;
    s32 a49;
    s32 t30;

    seed = D_800AE9D0_rand1;
    D_800B4E40_playerFootPoint.vx = D_800EC2A0_player.posX;
    D_800B4E40_playerFootPoint.vy = D_800EC2A0_player.posY;
    D_800B4E40_playerFootPoint.vz = D_800EC2A0_player.posZ;
    D_800B4E48_playerBodyPoint.vx = D_800EC2A0_player.posX;
    D_800B4E48_playerBodyPoint.vy = D_800EC2A0_player.posY - 0x80;
    D_800B4E48_playerBodyPoint.vz = D_800EC2A0_player.posZ;
    Effects_Draw_80069980();
    p = D_800B99C0_effects;
    for (i = 99; i >= 0; i--, p++) {
        if (p->type == 0) {
            continue;
        }

        run = 1;
        pc = p->pc;

        do {
            if (p->wait > 0) {
                p->wait--;
                break;
            }

            switch (*pc++) {
            default:
                printf(D_800A5CD0_strEffectIllegalCmd, p->type);

                for (k = -1; k < 5; k++) {
                    printf(D_800A5CF0_strFmtDSpace, pc[k]);
                }

                printf(D_800A5CF4_strNewline);
                run = 0;
                break;
            case 12:
                run = 0;
                p->mode = 0;
                p->wait = 0;
                break;
            case 13:
                p->mode = 0;
                p->wait = *pc++ - 1;
                run = 0;
                break;
            case 14:
                p->mode = 0;
                p->wait = *pc++;
                p->wait += RAND(*pc++) + 0xFFFF;
                run = 0;
                break;
            case 10:
                p->mode = 1;
                p->wait = *pc++ - 1;
                run = 0;
                break;
            case 11:
                p->mode = 1;
                p->wait = *pc++;
                p->wait += RAND(*pc++) + 0xFFFF;
                run = 0;
                break;
            case 1:
                p->sp++;
                if (p->sp >= 2) {
                    printf(D_800A5CF8_strEffectLoopDepth, p->type, pc[-1]);
                }

                p->ret[p->sp] = pc + 1;
                p->cnt[p->sp] = *(u8 *)pc;
                pc++;
                break;
            case 2:
                p->sp++;
                if (p->sp >= 2) {
                    printf(D_800A5CF8_strEffectLoopDepth, p->type, pc[-1]);
                }

                p->ret[p->sp] = pc + 2;
                p->cnt[p->sp] = *(u8 *)pc;
                pc++;
                p->cnt[p->sp] += RAND(*pc++);
                break;
            case 3:
                if (p->cnt[p->sp] != 0) {
                    p->cnt[p->sp]--;
                }

                if (p->cnt[p->sp] == 0) {
                    p->sp--;
                } else {
                    pc = p->ret[p->sp];
                }
                break;
            case 8:
                p->pos.vx += *pc++;
                p->pos.vy += *pc++;
                p->pos.vz += *pc++;
                break;
            case 9:
                p->pos.vx += RAND(*pc++);
                p->pos.vx -= *pc++;
                p->pos.vy += RAND(*pc++);
                p->pos.vy -= *pc++;
                p->pos.vz += RAND(*pc++);
                p->pos.vz -= *pc++;
                break;
            case 16:
                p->vx = *pc++;
                break;
            case 17:
                p->vy = *pc++;
                break;
            case 15:
                p->vx = *pc++;
                p->vy = *pc++;
                p->vz = *pc++;
                break;
            case 18:
                p->vz = *pc++;
                break;
            case 20:
                p->vx = RAND(*pc++);
                p->vx -= *pc++;
                break;
            case 21:
                p->vy = RAND(*pc++);
                p->vy -= *pc++;
                break;
            case 19:
                p->vx = RAND(*pc++);
                p->vx -= *pc++;
                p->vy = RAND(*pc++);
                p->vy -= *pc++;
            case 22:
                p->vz = RAND(*pc++);
                p->vz -= *pc++;
                break;
            case 23:
                p->vx += *pc++;
                p->vy += *pc++;
                p->vz += *pc++;
                break;
            case 24:
                p->vx = p->vx * *pc++ >> 12;
                p->vy = p->vy * *pc++ >> 12;
                p->vz = p->vz * *pc++ >> 12;
                break;
            case 25:
                p->noEvict = 0;
                break;
            case 26:
                p->noEvict = 1;
                break;
            case 27:
                p->noEvict = 2;
                break;
            case 33:
                p->w = *(u8 *)pc;
                pc++;
                p->h = *(u8 *)pc;
                pc++;
                break;
            case 34:
                p->w = *(u8 *)pc;
                pc++;
                p->w += RAND(*pc++);
                p->h = *(u8 *)pc;
                pc++;
                p->h += RAND(*pc++);
                break;
            case 35:
                a35 = *(u8 *)pc;
                pc++;
                p->w = a35;
                a35 += RANDS(*pc++);
                p->w = a35;
                p->h = a35;
                break;
            case 36:
                p->w = p->w * *pc++ >> 12;
                p->h = p->h * *pc++ >> 12;
                break;
            case 30:
                t30 = (u16)*pc++;
                a30 = (u16)*pc++;
                p->uv1.w = t30 + (a30 & 0xFF00);
                p->uv0.w = t30;
                p->uv2.w = t30 + (a30 & 0xFF);
                p->uv3.w = t30 + a30;
                break;
            case 31:
                a31 = *(u8 *)pc;
                pc++;
                p->uv0.b[0] += a31;
                p->uv1.b[0] += a31;
                p->uv2.b[0] += a31;
                p->uv3.b[0] += a31;
                break;
            case 32:
                a32 = *(u8 *)pc;
                pc++;
                p->uv0.b[1] += a32;
                p->uv1.b[1] += a32;
                p->uv2.b[1] += a32;
                p->uv3.b[1] += a32;
                break;
            case 37:
                p->color.w &= 0xFF000000;
                p->color.w |= *pc++;
                p->color.w |= *pc++ << 8;
                p->color.w |= *pc++ << 16;
                break;
            case 38:
                p->color.w &= 0xFFFF00FF;
                a38 = *pc++;
                p->color.w |= (a38 + (u16)RAND(*pc++)) << 8;
                break;
            case 39:
                p->pos.fade = *(u8 *)pc;
                pc++;
                break;
            case 40:
                a40 = *(u8 *)pc;
                pc++;
                p->pos.fade = a40;
                p->pos.fade = a40 + RAND(*pc++);
                break;
            case 41:
                p->color.b[3] &= 0xFD;
                break;
            case 42:
                p->tpage = 0x1C;
                p->color.b[3] |= 2;
                break;
            case 43:
                p->tpage = 0x3C;
                p->color.b[3] |= 2;
                break;
            case 44:
                p->tpage = 0x5C;
                p->color.b[3] |= 2;
                break;
            case 45:
                p->tpage = 0x7C;
                p->color.b[3] |= 2;
                break;
            case 46:
                p->color.b[3] &= 0xFE;
                break;
            case 47:
                p->color.b[3] |= 1;
                break;
            case 48:
                p->clut = ((*pc++ + 0x1F0) << 6) | 0x2C;
                break;
            case 49:
                a49 = *pc++;
                a49 += (u16)RAND(*pc++);
                p->clut = ((a49 + 0x1F0) << 6) | 0x2C;
                break;
            case 51:
                if (D_800EC2A0_player.groundY < p->pos.vy) {
                    memset(&s20, 0, 8);
                    s20.vx = p->pos.vx;
                    s20.vy = D_800EC2A0_player.groundY;
                    s20.vz = p->pos.vz;
                    s18 = s20;
                    Effect_Spawn_80069918(0x107, (int)&s18);
                    run = 0;
                    p->type = 0;
                } else if (D_800B4E50_waterSurfaceY < p->pos.vy) {
                    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                    memset(&s28, 0, 8);
                    run = 0;
                    s28.vx = p->pos.vx;
                    s28.vy = D_800B4E50_waterSurfaceY;
                    s28.vz = p->pos.vz;
                    s20 = s28;
                    Effect_SpawnRings_800702E4(&s20, D_800B1F00_waterSurfaceRing, 1, 0, 0);
                    p->type = 0;
                }
                break;
            case 52:
                s30 = *(SVECTOR *)&p->pos;
                s38.vx = p->pos.vx + p->vx * 3;
                s38.vy = p->pos.vy + p->vy * 3;
                s38.vz = p->pos.vz + p->vz * 3;
                Effect_DrawStrip_8006F430(&s30, 2, D_800B1C58_stripTextures + *pc++ * 8, p->w);
                break;
            case 4:
                p->type = 0;
                run = 0;
                break;
            }
        } while (run);

        p->pc = pc;

        if (p->type == 0) {
            continue;
        }

        if (p->mode == 0) {
            p->pos.vx += p->vx;
            p->pos.vy += p->vy;
            p->pos.vz += p->vz;
        }

        if (p->pos.fade > 0) {
            s32 r;
            s32 g;
            s32 b;
            r = p->color.b[0];
            g = p->color.b[1];
            b = p->color.b[2];
            r -= p->pos.fade;
            r = r < 0 ? 0 : (r > 0xFF ? 0xFF : r);
            g -= p->pos.fade;
            g = g < 0 ? 0 : (g > 0xFF ? 0xFF : g);
            b -= p->pos.fade;
            b = b < 0 ? 0 : (b > 0xFF ? 0xFF : b);
            p->color.w = (p->color.w & 0xFF000000) | (r | (g << 8) | (b << 16));
            p->color.b[0] = r;
            p->color.b[1] = g;
            p->color.b[2] = b;
        }
    }

    D_800AE9D0_rand1 = seed;
}

#undef RAND
#undef RANDS

// Resets the effect pools (Effect_ClearDebris_80071158, Effect_ClearRings_8006FEB4, Effect_ClearZigzags_80070BA8, DashHoop_ClearRingGlow_8006DB28, Effect_ClearGlows_8006EDAC, Effect_ClearStreaks_8006E08C). Called by Effects_Init_80069560 and GalaxyMonkey (Main and ResetRound).
void Effects_ClearPools_8006AA10(void) {
    Effect_ClearDebris_80071158();
    Effect_ClearRings_8006FEB4();
    Effect_ClearZigzags_80070BA8();
    DashHoop_ClearRingGlow_8006DB28();
    Effect_ClearGlows_8006EDAC();
    Effect_ClearStreaks_8006E08C();
}

// Updates and draws those pools each frame (Effect_UpdateDebris_800713D0, Effect_UpdateRings_8006FF48, Effect_UpdateZigzags_80070DF4, DashHoop_UpdateRingGlow_8006DB58, Effect_UpdateGlows_8006EE9C, Effect_UpdateStreaks_8006E220, Effect_UpdateChunks_800705C0, Capture_UpdateEffects_8006C734, Effect_UpdatePuffs_8006D608, Player_UpdateEffects_8006B860). Called by Game_InGame_8005BF90 (on non-exit frames), GalaxyMonkey's Play / HowTo and the cutscene players (Cutscene_PlayScene, Cutscene_PlayInGame).
void Effects_UpdatePools_8006AA58(void) {
    Effect_UpdateDebris_800713D0();
    Effect_UpdateRings_8006FF48();
    Effect_UpdateZigzags_80070DF4();
    DashHoop_UpdateRingGlow_8006DB58();
    Effect_UpdateGlows_8006EE9C();
    Effect_UpdateStreaks_8006E220();
    Effect_UpdateChunks_800705C0();
    Capture_UpdateEffects_8006C734();
    Effect_UpdatePuffs_8006D608();
    Player_UpdateEffects_8006B860();
}

// Break effect: 0x109 plus Effect_SpawnDebris_80071180, then by variant 0 effects 0x105/0x103 with SE 0x4B/0x5F, 1 SE 0x4D/0x5F, 2 SE 0xB9. Callers: Breakable_Update_800914CC (variants 1/2) and stage-module break mechanisms (Great Wall, Tranquil Temple, Dark Ruins, Frozen Ocean incl. its SpinBar, Specter Land room 47; all variant 1); no caller passes variant 0.
void Effect_Break_8006AAC0(void *pos, s32 model, s32 variant) {
    Effect_Spawn_80069918(0x109, (int)pos);
    Effect_SpawnDebris_80071180(pos, model);

    switch (variant) {
    case 0:
    default:
        Effect_Spawn_80069918(0x105, (int)pos);
        Effect_Spawn_80069918(0x103, (int)pos);
        Sound_PlaySE_800878D0(0x4B);
        Sound_PlaySE_800878D0(0x5F);
        break;
    case 1:
        Sound_PlaySE_800878D0(0x4D);
        Sound_PlaySE_800878D0(0x5F);
        break;
    case 2:
        Sound_PlaySE_800878D0(0xB9);
        break;
    }
}

// Effects 0x105 and 0x108 0x80 above Spike's position (y grows down), offset by his dir / 12. Only caller Mechanism_BreakableUpdate_8013E208 (Cryptic Relics).
void Effect_SpawnAtPlayer_8006AB70(void) {
    SVECTOR pos;
    SVECTOR v;

    memset(&v, 0, 8);
    v.vx = D_800EC2A0_player.posX + ((s16)D_800EC2A0_player.dir.vx / 12);
    v.vy = D_800EC2A0_player.posY - 0x80;
    v.vz = D_800EC2A0_player.posZ + ((s16)D_800EC2A0_player.dir.vz / 12);
    pos = v;
    Effect_Spawn_80069918(0x105, (int)&pos);
    Effect_Spawn_80069918(0x108, (int)&pos);
}
