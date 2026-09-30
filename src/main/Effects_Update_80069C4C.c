#include "ctx.h"
#include "player.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s8 fade;
    u8 pad;
} PPos;

typedef union {
    u32 w;
    u8 b[4];
} Col;

typedef union {
    u16 w;
    u8 b[2];
} UV;

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 mode;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ s8 sp;
    /* 0x04 */ s16 *pc;
    /* 0x08 */ s16 *ret[2];
    /* 0x10 */ u8 cnt[2];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ PPos pos;
    /* 0x1C */ s16 vx;
    /* 0x1E */ s16 vy;
    /* 0x20 */ s16 vz;
    /* 0x22 */ s16 wait;
    /* 0x24 */ UV uv0;
    /* 0x26 */ u16 tpage;
    /* 0x28 */ UV uv1;
    /* 0x2A */ u16 clut;
    /* 0x2C */ UV uv2;
    /* 0x2E */ UV uv3;
    /* 0x30 */ Col color;
    /* 0x34 */
} Particle;

extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern Player D_800EC2A0_player;
extern SVECTOR D_800B4E40_playerFootPoint;
extern SVECTOR D_800B4E48_playerBodyPoint;
extern s16 D_800B4E50_waterSurfaceY;
extern Particle D_800B99C0_effects[100];
extern char D_800A5CD0_strEffectIllegalCmd[];
extern char D_800A5CF0[];
extern char D_800A5CF4[];
extern char D_800A5CF8_strEffectLoopDepth[];
extern u8 D_800B1F00[];
extern u8 D_800B1C58_stripTextures[];

extern void Effects_Draw_80069980(void);
extern void func_800A3800();
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, void *);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);

#define RAND(n) ((u16)((((seed = seed * 5 + 1) & 0xFFFF) >> 8) * (n) >> 8))
#define RANDS(n) ((((seed = seed * 5 + 1) & 0xFFFF) >> 8) * (n) >> 8)

// Per-frame effects update (called by Game_InGame): anchors D_800B4E40_playerFootPoint / D_800B4E48_playerBodyPoint
// at Spike's feet and 0x80 above, then steps each of the 100 particles in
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
    Particle *p;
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
        if (p->active == 0) {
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
                func_800A3800(D_800A5CD0_strEffectIllegalCmd, p->active);
                for (k = -1; k < 5; k++) {
                    func_800A3800(D_800A5CF0, pc[k]);
                }
                func_800A3800(D_800A5CF4);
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
                    func_800A3800(D_800A5CF8_strEffectLoopDepth, p->active, pc[-1]);
                }
                p->ret[p->sp] = pc + 1;
                p->cnt[p->sp] = *(u8 *)pc;
                pc++;
                break;
            case 2:
                p->sp++;
                if (p->sp >= 2) {
                    func_800A3800(D_800A5CF8_strEffectLoopDepth, p->active, pc[-1]);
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
                p->unk2 = 0;
                break;
            case 26:
                p->unk2 = 1;
                break;
            case 27:
                p->unk2 = 2;
                break;
            case 33:
                p->unk12 = *(u8 *)pc;
                pc++;
                p->unk13 = *(u8 *)pc;
                pc++;
                break;
            case 34:
                p->unk12 = *(u8 *)pc;
                pc++;
                p->unk12 += RAND(*pc++);
                p->unk13 = *(u8 *)pc;
                pc++;
                p->unk13 += RAND(*pc++);
                break;
            case 35:
                a35 = *(u8 *)pc;
                pc++;
                p->unk12 = a35;
                a35 += RANDS(*pc++);
                p->unk12 = a35;
                p->unk13 = a35;
                break;
            case 36:
                p->unk12 = p->unk12 * *pc++ >> 12;
                p->unk13 = p->unk13 * *pc++ >> 12;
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
                p->clut = 0x1C;
                p->color.b[3] |= 2;
                break;
            case 43:
                p->clut = 0x3C;
                p->color.b[3] |= 2;
                break;
            case 44:
                p->clut = 0x5C;
                p->color.b[3] |= 2;
                break;
            case 45:
                p->clut = 0x7C;
                p->color.b[3] |= 2;
                break;
            case 46:
                p->color.b[3] &= 0xFE;
                break;
            case 47:
                p->color.b[3] |= 1;
                break;
            case 48:
                p->tpage = ((*pc++ + 0x1F0) << 6) | 0x2C;
                break;
            case 49:
                a49 = *pc++;
                a49 += (u16)RAND(*pc++);
                p->tpage = ((a49 + 0x1F0) << 6) | 0x2C;
                break;
            case 51:
                if (D_800EC2A0_player.groundY < p->pos.vy) {
                    func_800A3820(&s20, 0, 8);
                    s20.vx = p->pos.vx;
                    s20.vy = D_800EC2A0_player.groundY;
                    s20.vz = p->pos.vz;
                    s18 = s20;
                    Effect_Spawn_80069918(0x107, &s18);
                    run = 0;
                    p->active = 0;
                } else if (D_800B4E50_waterSurfaceY < p->pos.vy) {
                    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                    func_800A3820(&s28, 0, 8);
                    run = 0;
                    s28.vx = p->pos.vx;
                    s28.vy = D_800B4E50_waterSurfaceY;
                    s28.vz = p->pos.vz;
                    s20 = s28;
                    Effect_SpawnRings_800702E4(&s20, D_800B1F00, 1, 0, 0);
                    p->active = 0;
                }
                break;
            case 52:
                s30 = *(SVECTOR *)&p->pos;
                s38.vx = p->pos.vx + p->vx * 3;
                s38.vy = p->pos.vy + p->vy * 3;
                s38.vz = p->pos.vz + p->vz * 3;
                Effect_DrawStrip_8006F430(&s30, 2, D_800B1C58_stripTextures + *pc++ * 8, p->unk12);
                break;
            case 4:
                p->active = 0;
                run = 0;
                break;
            }
        } while (run);
        p->pc = pc;
        if (p->active == 0) {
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
