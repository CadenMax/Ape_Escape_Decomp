// player_effect_tail.c: the tail of player_effect.c: drawing the RC car's signal, 0x8006D0A4-0x8006D518,
// RCCar_DrawSignal. The link layout shows one original file from Effect_DrawGlow at 0x8006AC50 to here
// (nop padding on both sides: 1 word after Effect_SpawnAtPlayer, 2 before Effect_AddPuff at 0x8006D520; a
// change of subject at Propeller_FlightParticles (0x8006CF50) may be a second file, nothing decides it);
// it is split off only because no single compiler setting of this build reproduces the whole file:
// RCCar_DrawSignal needs the default register count and the player effects before it -mhard-float. This
// part builds with 2.8.1 -O2 -G0 and GNU as.
#include "ctx.h"
#include "game.h"
#include "rccar.h"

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

// The RC car signal state D_800BAE50_rcSignalEmitter.
typedef struct {
    SVECTOR pos;
    u8 unk8;
    u8 phase;                           // strip start step: the strips start k/16 of the way from the emitter to the car, k = phase, advanced (k + 1) % 12 each draw; RCCar_ResetSignal sets 0x10
} RcSignalEmitter;

// RCCar_DrawSignal_8006D0A4's scratchpad work area.
typedef struct {
    s32 otz;
    s32 sxy;
} SignalScratch;

extern Game D_800EC410_game;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69C2_camLookMode;
extern RcSignalEmitter D_800BAE50_rcSignalEmitter;
extern RCCar D_800F5AE0_rcCar;
extern u16 D_800AE9D0_rand1;
extern u8 D_800B1C80_signalStripTex[];
extern MATRIX D_800E7980_viewMatrix;

extern s32 Game_PlayerInControl_8005DCA8(void);
extern s32 Player_IsSwimming_80068BDC(void);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, u8 *, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// RC car signal: with the RC car held (and not in playerMode 0xA, look mode, swimming or out of control), on odd frames draws two short strips (Effect_DrawStrip_8006F430) stepping along the line from the remote's antenna D_800BAE50_rcSignalEmitter to the car, and on even frames a small sparkle sprite at the antenna (both seen in the running game). Called by RCCar_Draw.
void RCCar_DrawSignal_8006D0A4(void) {
    SVECTOR v[2];
    SignalScratch *scr = (SignalScratch *)0x1F800000;
    RCCar *pl;
    PolyFT4 *p;
    OtTag *ot;
    s32 frame;
    s32 k;
    s32 i, j;
    s32 bi;
    RcSignalEmitter *e;
    s32 z;
    s16 sx;
    s32 sy;
    u8 u;
    s16 hw, hh;

    if (D_800EC392_heldGadget != 7) {
        return;
    }

    if (D_800EC410_game.playerMode == 0xA) {
        return;
    }

    if (D_800E69C2_camLookMode == 1) {
        return;
    }

    if (Game_PlayerInControl_8005DCA8() == 0) {
        return;
    }

    if (Player_IsSwimming_80068BDC() != 0) {
        return;
    }

    e = &D_800BAE50_rcSignalEmitter;
    k = e->phase;
    frame = D_800EC410_game.frame;
    e->phase = (k + 1) % 12;

    if (frame & 1) {
        pl = &D_800F5AE0_rcCar;

        for (j = 0; j < 2; j++) {
            SVECTOR *w = v;
            RCCar *q = pl;

            for (i = 0; i < 2; i++) {
                w[i].vx = (q->posX * k + e->pos.vx * (16 - k)) / 16;
                w[i].vy = ((q->posY - 0x20) * k + e->pos.vy * (16 - k)) / 16;
                w[i].vz = (q->posZ * k + e->pos.vz * (16 - k)) / 16;
                k += 2;
            }

            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Effect_DrawStrip_8006F430(v, 2, D_800B1C80_signalStripTex, ((D_800AE9D0_rand1 >> 8) & 3) + 2);
            k = (k + 5) % 14;
        }
    }

    if (frame & 1) {
        return;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    gte_ldv0(e);
    gte_rtps();
    gte_stsxy(&scr->sxy);
    gte_stszotz(&scr->otz);
    z = scr->otz;
    if ((u32)(z - 1) >= 0xFFF) {
        return;
    }

    hh = 0x5B4 / z;
    u = ((frame >> 1) % 3) * 16 - 0x2F;
    hw = 0x668 / z;
    p = (PolyFT4 *)D_800EC410_game.prim;
    sx = scr->sxy;
    sy = scr->sxy >> 16;
    bi = D_800EC410_game.bufIdx;
    p->tag.len = 9;
    p->c0 = 0x2F000000;
    p->uv0 = u | 0x7EAC3800;
    p->uv1 = (u + 0xE) | 0x3C3800;
    p->uv2 = u | 0x4600;
    p->uv3 = (u + 0xE) | 0x4600;
    p->xy0 = ((sy - hh) << 16) | ((sx - hw) & 0xFFFF);
    p->xy1 = ((sy - hh) << 16) | ((sx + hw) & 0xFFFF);
    p->xy2 = ((sy + hh) << 16) | ((sx - hw) & 0xFFFF);
    p->xy3 = ((sy + hh) << 16) | ((sx + hw) & 0xFFFF);
    ot = (OtTag *)D_800EC410_game.db[bi].ot;
    p->tag.addr = ot[scr->otz].addr;
    ot[scr->otz].addr = (u32)p;
    p++;
    D_800EC410_game.prim = (u8 *)p;
}
