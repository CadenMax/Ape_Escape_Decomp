// effect_tail.c: the particle effects, the tail of their original file (effect.c): stepping the particle
// scripts, the effect pools' clear and update, breaking an object into debris and spawning at the player,
// 0x80069C4C-0x8006AC4C, Effects_Update .. Effect_SpawnAtPlayer in address order. The link layout shows one
// original file from Effects_Init at 0x80069560 to here (nop padding on both sides: 2 words after
// Vram_AnimateTextures, 1 before Effect_DrawGlow at 0x8006AC50, no boundary in between); it is split in two
// only because no single compiler setting of this build reproduces both halves: Effects_Update needs the
// default register count and Effects_Draw -mhard-float. This half builds with 2.8.1 -O2 -G0 and GNU as.
#include "ctx.h"
#include "effect.h"
#include "player.h"

extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern Player D_800EC2A0_player;
extern SVECTOR D_800B4E40_playerFootPoint;
extern SVECTOR D_800B4E48_playerBodyPoint;
extern s16 D_800B4E50_waterSurfaceY;
extern EffectParticle D_800B99C0_effects[100];
extern char D_800A5CD0_strEffectIllegalCmd[];
extern char D_800A5CF0_strFmtDSpace[];
extern char D_800A5CF4_strNewline[];
extern char D_800A5CF8_strEffectLoopDepth[];
extern u8 D_800B1F00_waterSurfaceRing[];
extern u8 D_800B1C58_stripTextures[];

extern void Effects_Draw_80069980(void);
extern void printf();
extern void memset(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, void *);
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
                    Effect_Spawn_80069918(0x107, &s18);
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
    Effect_Spawn_80069918(0x109, pos);
    Effect_SpawnDebris_80071180(pos, model);

    switch (variant) {
    case 0:
    default:
        Effect_Spawn_80069918(0x105, pos);
        Effect_Spawn_80069918(0x103, pos);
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
    Effect_Spawn_80069918(0x105, &pos);
    Effect_Spawn_80069918(0x108, &pos);
}
