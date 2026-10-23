// player_effect.c: effects around the player and gadgets: glows, the light column, hits, explosions,
// ground impacts, splashes and the water surface, the boat's splashes, hurt flashes, the two-step jump,
// capture, warping in and out, the gadget switch glow, pushing, the propeller's particles and the RC car
// signal, 0x8006AC50-0x8006D518, Effect_DrawGlow .. RCCar_DrawSignal in address order. One of the
// developers' original files, recovered from the link layout (nop padding on both sides: 1 word after
// Effect_SpawnAtPlayer, 2 before Effect_AddPuff at 0x8006D520; its data D_800B1970_glowCluts .. starts on
// a 16-byte boundary but interleaves with the neighbours' data, and nothing decides whether the change of
// subject at Propeller_FlightParticles (0x8006CF50) is a second file). It builds in two parts, because no
// single compiler setting of this build reproduces the whole file: Effect_DrawGlow, Capture_UpdateEffects
// and the warp effects need -mhard-float (the loop-invariant hoisting pin) and RCCar_DrawSignal, the last
// function, the default register count (2.8.1 -O2 -G0). Both parts use GNU as.
#include "ctx.h"
#include "game.h"
#include "player.h"
#include "effect.h"
#include "pad.h"
#include "vehicle.h"
#include "camera.h"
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

// Effect_DrawGlow_8006AC50's scratchpad work area.
typedef struct {
    SVECTOR v;
    s32 c;
    s32 s;
    s32 otz;
    s32 sxy;
} GlowScratch;

// A 4 x s16 position.
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} Vec4h;

// The light column D_800BAE28_lightColumn: its base and the follow-up timer.
typedef struct {
    Vec4h vec;
    s32 timer;                          // 0x08 frames left, 0x10F from Effect_StartLightColumn_8006B37C
} LightColumn;

// 8 bytes copied as one unaligned block.
typedef struct Bytes8 {
    s8 unk0[8];
} Bytes8;

// D_800BAE28_lightColumn as Effect_StartLightColumn_8006B37C writes it: the base copied as bytes.
typedef struct {
    Bytes8 pos;                         // 0x00 column base
    s32 timer;                          // 0x08 frames of follow-up effects left (0x10F)
} LightColumnBytes;

// The area box Room_AreaAt_80079858 leaves at 0x1F8003D4.
typedef struct {
    u8 pad0[0xA];
    u16 y;                              // 0x0A area box y, its base (y grows down: the top is y - sizeY)
    u8 padC[4];
    u16 sizeY;                          // 0x10 area box height (the top is y - sizeY)
} AreaBoxScratch;

// A 3 x s16 position.
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

// The capture effect's position D_800BAE44_captureEffectPos.
typedef struct {
    u16 vx;                             // 0x00 effect position x
    s16 vy;                             // 0x02 effect position y
    u16 vz;                             // 0x04 effect position z
} CaptureEffectPos;

// The position Capture_StartEffects_8006C704 is given: three words, of which the low halves are read.
typedef struct {
    s16 x;                              // 0x00 position x (low half of an s32)
    s16 unk2;
    s16 y;                              // 0x04 position y (low half of an s32)
    s16 unk6;
    s16 z;                              // 0x08 position z (low half of an s32)
} CapturePosArg;

// The capture effect state D_800BAE40_captureEffect.
typedef struct {
    u8 timer;                           // 0x00 frames left of the capture effect (0x1E at start, 0 = idle)
    u8 pad1[3];
    SVECTOR pos;
} CaptureEffect;

// A ring template (0x54 bytes; Effect_SpawnRings_800702E4).
typedef struct {
    u8 pad[0x54];
} RingTemplate;

// The RC car signal state D_800BAE50_rcSignalEmitter.
typedef struct {
    u16 vx;                             // 0x00 emitter position x
    u16 vy;                             // 0x02 emitter position y
    u16 vz;                             // 0x04 emitter position z
    u8 pad6[2];
    u8 unk8;
    u8 phase;                           // strip start step: the strips start k/16 of the way from the emitter to the car, k = phase, advanced (k + 1) % 12 each draw; RCCar_ResetSignal sets 0x10
} RcSignalEmitter;

// D_800B4E48_playerBodyPoint read as unsigned halfwords (Player_GadgetSwitchGlow_8006CE40).
typedef struct BodyPointU16 {
    u16 vx;                             // 0x00 body point x
    u16 vy;                             // 0x02 body point y
    u16 vz;                             // 0x04 body point z
} BodyPointU16;

// A MATRIX whose translation words are read as their low halves (RCCar_SetSignalOrigin_8006D01C).
typedef struct TransMatrixHalves {
    u8 unk0[0x14];
    u16 transX;                         // MATRIX translation (low half of t[])
    u16 unk16;
    u16 transY;                         // MATRIX translation (low half of t[])
    u16 unk1A;
    u16 transZ;                         // MATRIX translation (low half of t[])
} TransMatrixHalves;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u16 D_800B1970_glowCluts[];
extern MATRIX D_800E7980_viewMatrix;
extern LightColumn D_800BAE28_lightColumn;
extern u8 D_800B1974_lightColumnRings[];
extern RingTemplate D_800B1D08_ringTemplate1;
extern u8 D_800B1FFC_explosionDisc[];
extern s32 D_800B1CB4_ringTemplates;
extern Player D_800EC2A0_player;
extern WaterEffect D_800BAE38_playerEffect;
extern s32 D_800BAE30;
extern s16 D_800B4E50_waterSurfaceY;
extern u16 D_800BAE3C_waterEffectSurfaceY;
extern u8 D_800BAE3B_playerInWater;
extern u8 D_800E69C2_camLookMode;
extern s32 D_800EC310_playerStateFlags;
extern u8 D_800B1E04_waterRing[];
extern u8 D_800B4E40_playerFootPoint[];
extern Vehicle *D_800B4E84_vehicle;
extern Pad D_800E53E0_pad;
extern SVECTOR D_800B4E48_playerBodyPoint;
extern u32 D_800EC398_playerColourTarget;
extern u16 D_800BAE3E_hurtEffectTimer;
extern u8 D_800B1F54_twoStepJumpRing[];
extern CaptureEffectPos D_800BAE44_captureEffectPos;
extern CaptureEffect D_800BAE40_captureEffect;
extern s32 D_800B1B6C_tiltedRingsTemplate;
extern s32 D_800B1BC0_captureStartRing;
extern s32 D_800B1B18_lateRingsTemplate;
extern RingTemplate D_800B1A1C_captureEndColumn[];
extern SVECTOR D_800BAE20_warpInBoltPos;
extern s32 D_800EC300_playerDir;
extern s16 D_800EC3A0_playerFlyTimer;
extern s32 D_800B1A70_warpOutColumn; // the same template as D_800B1A1C_captureEndColumn[1] (0x54 bytes each)
extern CameraCtl D_800E6990_cameraCtl;
extern RcSignalEmitter D_800BAE50_rcSignalEmitter;
extern u8 *D_800EC19C_rcRemoteVerts;

void Player_UpdateWaterEffects_8006BA8C(void);
void Player_UpdateHurtEffect_8006C394(void);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern s16 Ground_GetHeight_80043420(s32 x, s32 y, s32 z);
extern void func_8013F0C0(void);
extern void memset(void *arg0, s32 arg1, s32 arg2);
extern void Room_AreaAt_80079858(s32, s32, s32);
extern int abs(int);
extern void Effect_SpawnWaterGlow_8006EF68(void *);
extern void Effect_SpawnPuffSmall_8006D5E8(void *arg0);
extern void Effect_SpawnZigzag_80070BD0(void *pos, u8 posIsVector, s32 tmplFlags, s32 scale);
extern void ApplyMatrixSV(void *, void *, void *);

// ---- Glows, light column and impacts -------------------------------------

// Draws screen-aligned textured quads 0xD6 above pos (y grows down): 1 layer, or 4 when flag is set and the camera eye is within 0x335 of pos vertically; each layer is a pair of quads offset to either side along a direction that turns with the frame counter, randomly sized and tinted by mode (0 blue, 1 yellow-orange, 2 red). Callers: Title_DrawScene, Monkey_UpdateLamp_80039C58 and zako types 0x10/0x1B/0x30/0x42 in stage modules.
void Effect_DrawGlow_8006AC50(SVECTOR *pos, s32 mode, s32 flag) {
    GlowScratch *scr = (GlowScratch *)0x1F800000;
    PolyFT4 *p;
    OtTag *ot;
    Game *gc;
    s32 n, i, j;
    s32 a;
    s32 d;
    u32 z;
    u16 sx;
    s16 sy;
    s32 sz, w, h;
    s32 dx, dy;
    u32 r, g, b;
    u32 r4, ra, rb; s16 r5;
    u16 *uvt;
    u32 x0, x1, y0, y1, xy0, xy1, xy2, xy3;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    gc = &D_800EC410_game;
    a = (gc->frame & 0xF) << 8;
    scr->c = rcos(a) * 48 >> 12;
    scr->s = rsin(a) * 48 >> 12;

    if (!flag || ((pos->vy - gc->cameraEye.vy) >= 0 ? (pos->vy - gc->cameraEye.vy) : (gc->cameraEye.vy - pos->vy)) >= 0x335) {
        n = 1;
    } else {
        n = 4;
    }

    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (OtTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 0; i < n; i++) {
        for (j = -1; j < 2; j += 2) {
            scr->v.vx = pos->vx + scr->c * i * j;
            scr->v.vy = pos->vy - 0xD6;
            scr->v.vz = pos->vz + scr->s * i * j;
            gte_ldv0(&scr->v);
            gte_rtps();
            gte_stsxy(&scr->sxy);
            gte_stszotz(&scr->otz);
            sy = scr->sxy >> 16;
            sx = scr->sxy;
            if ((u32)(scr->otz - 1) < 0xFFF && (u16)(sx + 0x20) < 0x1C1 && sy >= -0x20 && sy < 0x121) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                sz = i * 4 + (s16)(((D_800AE9D0_rand1 >> 8) & 7) + 6);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                w = sz + ((D_800AE9D0_rand1 >> 8) & 0xF) * i / 4;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                h = sz + ((D_800AE9D0_rand1 >> 8) & 0xF) * i / 4;
                dx = (u32)(h * 23930880) / 92160 / scr->otz;
                dy = (u32)(w * 328) / scr->otz;
                r4 = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r4;
                r4 >>= 8;
                r5 = D_800AE9D2_rand2 * 5 + 1;
                xy0 = ((sy - (s16)dx) << 16) | (((s16)sx - (s16)dy) & 0xFFFF);
                xy1 = ((sy - (s16)dx) << 16) | ((s16)sx + (s16)dy);
                xy2 = ((sy + (s16)dx) << 16) | (((s16)sx - (s16)dy) & 0xFFFF);
                xy3 = ((sy + (s16)dx) << 16) | ((s16)sx + (s16)dy);
                D_800AE9D2_rand2 = r5;
                r5 >>= 8;
                rb = r5 & 0x1F;
                ra = r4 & 0x1F;

                switch (mode) {
                case 0:
                default:
                    r = 0x18;
                    g = rb + 0x18;
                    b = ra + 0x40;
                    break;
                case 1:
                    r = ra + 0x28;
                    g = rb + 0x20;
                    b = 0x10;
                    break;
                case 2:
                    r = ra + 0x38;
                    g = 0x14;
                    b = (rb >> 1) + 8;
                    break;
                }

                if (n >= 2) {
                    r = (r >> 2) + ((r * (n - i + 1)) >> 2);
                    g = (g >> 2) + ((g * (n - i + 1)) >> 2);
                    b = (b >> 2) + ((b * (n - i + 1)) >> 2);
                }

                p->tag.len = 9;
                p->c0 = (b << 16) | (g << 8) | r | 0x2E000000;
                p->xy0 = xy0;
                p->xy1 = xy1;
                p->xy2 = xy2;
                p->xy3 = xy3;
                p->uv0 = D_800B1970_glowCluts[(i & 3) == 2] << 16;
                p->uv1 = 0x3B003F;
                p->uv2 = 0x3F00;
                p->uv3 = 0x3F3F;
                p->tag.addr = ot[scr->otz].addr;
                ot[scr->otz].addr = (u32)p;
                p++;
            }
        }
    }

    D_800EC410_game.prim = (u8 *)p;
}

// While D_800BAE28_lightColumn.timer counts down (0x10F from Effect_StartLightColumn_8006B37C), spawns effects 5 / 0x2B at a random point up to 0x1FE above it (y grows down) and, every 4th frame, the two ring templates D_800B1974_lightColumnRings (Effect_SpawnRings_800702E4) at D_800BAE28_lightColumn's fixed position with a random height offset. Called each frame by Player_UpdateEffects_8006B860.
void Effect_UpdateLightColumn_8006B1C8(void) {
    Vec4h pos;

    if (D_800BAE28_lightColumn.timer != 0) {
        pos = D_800BAE28_lightColumn.vec;
        D_800BAE28_lightColumn.timer--;
        if ((D_800BAE28_lightColumn.timer & 3) == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.y = D_800BAE28_lightColumn.vec.y - (D_800AE9D0_rand1 >> 9);
            Effect_SpawnRings_800702E4(&pos, &D_800B1974_lightColumnRings[0], 1, 0, 0);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.y = D_800BAE28_lightColumn.vec.y - (D_800AE9D0_rand1 >> 9);
            Effect_SpawnRings_800702E4(&pos, &D_800B1974_lightColumnRings[0x54], 1, 0, 0);
        }

        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.x = D_800BAE28_lightColumn.vec.x + ((D_800AE9D0_rand1 >> 8) - 128);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.y = D_800BAE28_lightColumn.vec.y - ((D_800AE9D0_rand1 >> 8) * 2);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.z = D_800BAE28_lightColumn.vec.z + ((D_800AE9D0_rand1 >> 8) - 128);
        Effect_Spawn_80069918(5, &pos);
        Effect_Spawn_80069918(0x2B, &pos);
    }
}

// Was Effect_BigBurst. Starts the light column at a point (in game, Jungle River: a tall blue-white column of
// light rises from the type-0x19 platform for 0x10F frames; in-game check 2026-10-09): 40 x effect 0x29, effect 0x112, 2 copies of ring template D_800B1D08_ringTemplate1, starts Effect_UpdateLightColumn_8006B1C8's 0x10F-frame timer, Camera_Shake(1), SE 0xA7.
void Effect_StartLightColumn_8006B37C(Bytes8 *pos) {
    s32 i;

    i = 0;
    do {
        Effect_Spawn_80069918(0x29, pos);
        i++;
    } while (i < 0x28);

    Effect_Spawn_80069918(0x112, pos);
    Effect_SpawnRings_800702E4(pos, &D_800B1D08_ringTemplate1, 2, 0, (void *)0);
    ((LightColumnBytes *)&D_800BAE28_lightColumn)->pos = *pos;
    D_800BAE28_lightColumn.timer = 0x10F;
    Camera_Shake_80048A20(1);
    Sound_PlaySE_800878D0(0xA7);
}

// Effect 0x113 at the given point.
void Effect_Hit_8006B42C(s32 pos) {
    Effect_Spawn_80069918(0x113, (void *)pos);
}

// Explosion at (x, y, z): effect 0x10D, a kind-0 glow (Effect_SpawnGlow_8006EDD8, radius 0x320), two ring templates from D_800B1FFC_explosionDisc (Effect_SpawnRings_800702E4, the second 0x20 higher), 16 x effect 0x17, 16 scattered effect 7, Camera_Shake(1). Callers include Monkey_Explode_80036CA4, Player_SetMode_8007B3D4 (mode 1 with D_800B4E84_vehicle's hp at 0), the tank idle updates, the Specter Land / TV Tower / Final Get bosses, zako types 0x3F/0x42/0x6A/0x6B and Cryptic Relics' breakable mechanism.
void Effect_Explosion_8006B450(s16 x, s16 y, s16 z) {
    SVECTOR pos;
    s32 i;

    pos.vx = x;
    pos.vy = y;
    pos.vz = z;
    Effect_Spawn_80069918(0x10D, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x320, 0);
    Effect_SpawnRings_800702E4(&pos, &D_800B1FFC_explosionDisc[0], 1, 0, 0);
    pos.vy -= 0x20;
    Effect_SpawnRings_800702E4(&pos, &D_800B1FFC_explosionDisc[-0x24C], 1, 0, 0);
    i = 0;
    do {
        Effect_Spawn_80069918(0x17, &pos);
        i++;
    } while (i < 0x10);

    for (i = 0; i < 0x10; i++) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vx = (x + (D_800AE9D0_rand1 >> 8)) - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vy = y - (D_800AE9D0_rand1 >> 8);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vz = (z + (D_800AE9D0_rand1 >> 8)) - 0x80;
        Effect_Spawn_80069918(7, &pos);
    }

    Camera_Shake_80048A20(1);
}

// Ground impact at (x, z), 0x10 above the ground height under (x, y, z): ring template D_800B1CB4_ringTemplates (Effect_SpawnRings_800702E4, laid flat), Camera_Shake(1), 25 scattered effect 0x16.
void Effect_GroundImpact_8006B5D0(s16 x, s16 y, s16 z) {
    SVECTOR pos;
    s16 gy;
    s32 i;

    gy = Ground_GetHeight_80043420(x, y, z) - 0x10;
    pos.vx = x;
    pos.vy = gy;
    pos.vz = z;
    Effect_SpawnRings_800702E4(&pos, &D_800B1CB4_ringTemplates, 1, 4, 0);
    Camera_Shake_80048A20(1);
    i = 0x18;
    do {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vx = x + ((D_800AE9D0_rand1 >> 8) + 0xFF80);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vy = gy + (D_800AE9D0_rand1 >> 10);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.vz = z + ((D_800AE9D0_rand1 >> 8) + 0xFF80);
        Effect_Spawn_80069918(0x16, &pos);
    } while (--i >= 0);
}

// ---- Ground, puffs and water ---------------------------------------------

// Script callback D_800B035C_playerScriptCallbacks[2]: effect 5 on the ground below Spike.
void Player_SpawnGroundEffect_8006B710(void) {
    u16 buf[3];

    buf[0] = (u16) D_800EC2A0_player.posX;
    buf[1] = Ground_GetHeight_80043420(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    buf[2] = (u16) D_800EC2A0_player.posZ;
    Effect_Spawn_80069918(5, buf);
}

// PlayerScript_Empty_8006B764 - verified byte-identical
// Script callback D_800B035C_playerScriptCallbacks[4]: empty.
void PlayerScript_Empty_8006B764(void) {
}

// Script callback D_800B035C_playerScriptCallbacks[3] (also Player_Update): every other frame, effect 4 (the generic puff BNS modules also use for shot trails and debris) behind the body centre (pos - move * 2, y - 0x20); in room 2 calls func_8013F0C0 instead. Player_Update calls it only while velSettled is 0, i.e. while Spike's speed is changing: in PCSX-Redux (run --watch exec:0x8006B76C) a run from standing in `fossil-field-idle` calls it at ticks 5 and 9 and never after, so it is a kick-up puff on acceleration, not footstep dust.
void Player_SpawnPuff_8006B76C(void) {
    Vec4h effectPos;
    Vec4h pos;

    if (D_800EC410_game.room == 2) {
        func_8013F0C0();
        return;
    }

    if (D_800EC410_game.frame & 1) {
        memset(&pos, 0, 8);
        pos.x = D_800EC2A0_player.posX - (D_800EC2A0_player.moveX * 2);
        pos.y = D_800EC2A0_player.posY - 0x20;
        pos.z = D_800EC2A0_player.posZ - (D_800EC2A0_player.moveZ * 2);
        effectPos = pos;
        Effect_Spawn_80069918(4, &effectPos);
    }
}

// Clears the player effect state D_800BAE38_playerEffect (splash and drip timers, in-water flag, hurt-effect timer; hurtKind is left as it is) and D_800BAE30. Called by Effects_Init.
void Player_ResetEffects_8006B83C(void) {
    D_800BAE38_playerEffect.splashTimer = 0;
    D_800BAE38_playerEffect.dripTimer = 0;
    D_800BAE38_playerEffect.inWater = 0;
    D_800BAE38_playerEffect.hurtTimer = 0;
    D_800BAE30 = 0;
}

// Per-frame player effects (last pass of Effects_UpdatePools_8006AA58): Effect_UpdateLightColumn_8006B1C8, then while Game_PlayerInControl the water effects, the hurt effect and Effect_DrawWaterGlows_8006EFE8.
void Player_UpdateEffects_8006B860(void) {
    Effect_UpdateLightColumn_8006B1C8();

    if (Game_PlayerInControl_8005DCA8() != 0) {
        Player_UpdateWaterEffects_8006BA8C();
        Player_UpdateHurtEffect_8006C394();
        Effect_DrawWaterGlows_8006EFE8();
    }
}

void Player_SplashIn_8006B8A8(void) {
    AreaBoxScratch *p = (AreaBoxScratch *)0x1F8003D4;
    SVECTOR pos;
    SVECTOR tmp;
    s16 temp;

    if (D_800BAE38_playerEffect.splashTimer == 0) {
        Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
        temp = p->y - p->sizeY;
        D_800BAE38_playerEffect.surfaceY = temp;
        D_800B4E50_waterSurfaceY = temp;
        memset(&tmp, 0, 8);
        tmp.vx = D_800EC2A0_player.posX;
        tmp.vy = D_800BAE38_playerEffect.surfaceY;
        tmp.vz = D_800EC2A0_player.posZ;
        pos = tmp;
        Effect_Spawn_80069918(0x100, &pos);
        Sound_PlaySE_800878D0(0x72);
        D_800BAE38_playerEffect.dripTimer = 0;
        D_800BAE38_playerEffect.splashTimer = D_800EC2A0_player.moveY / 2;
        if (D_800BAE38_playerEffect.splashTimer >= 0x15) {
            D_800BAE38_playerEffect.splashTimer = 0x14;
        }
    }
}

void Player_SplashOut_8006B9B0(void) {
    SVECTOR pos;
    s32 speed;
    s32 se;

    pos.vx = D_800EC2A0_player.posX;
    pos.vy = D_800BAE3C_waterEffectSurfaceY;
    pos.vz = D_800EC2A0_player.posZ;
    Effect_Spawn_80069918(0x101, &pos);
    speed = D_800EC2A0_player.moveY;
    if (speed < 0) {
        speed = -speed;
    }

    se = 0x74;

    if ((speed >= 0x11) && ((D_800EC2A0_player.groundY - D_800EC2A0_player.posY) < 0xC0)) {
        se = 0x9D;
    }

    Sound_PlaySE_800878D0(se);
    D_800BAE38_playerEffect.dripTimer = 0x34;
    D_800BAE38_playerEffect.splashTimer = 0;
}

// Returns 1 when Spike is in a water zone (D_800BAE3B_playerInWater) with the surface more than 0x100 above posY; Camera_FollowStep then uses the underwater distance 0x294.
s32 Player_IsUnderwater_8006BA58(void) {
    s32 ret;

    ret = 0;

    if (D_800BAE3B_playerInWater != 0) {
        ret = D_800EC2A0_player.posY - 0x100;
        ret = D_800EC2A0_player.waterY < ret;
    }

    return ret;
}

// Per-frame water effects: tracks entering a water zone (area >> 12 == 1; splash 0x101 + SE 0x9D when |moveY| >= 0x11 with the ground 0x31-0x8F below), splash effects 0x12/0x15 while splashTimer runs, droplets 0x11 while dripTimer runs, Player_SplashOut, water glows (Effect_SpawnWaterGlow) and rings at waterY, and wake 0x14 at the feet while moving.
void Player_UpdateWaterEffects_8006BA8C(void) {
    AreaBoxScratch *p = (AreaBoxScratch *)0x1F8003D4;
    SVECTOR pos;
    SVECTOR pos2;
    SVECTOR ringPos;
    SVECTOR ringTmp;
    s16 temp;
    s32 flag;
    s32 flag2;
    s32 v;
    s32 d;
    s32 n;
    u32 rnd;

    flag = (D_800EC2A0_player.area >> 12) == 1;
    if (flag != D_800BAE38_playerEffect.inWater && flag != 0) {
        Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
        temp = p->y - p->sizeY;
        D_800BAE38_playerEffect.surfaceY = temp;
        D_800B4E50_waterSurfaceY = temp;
        v = abs(D_800EC2A0_player.moveY);
        if (v >= 0x11) {
            d = D_800EC2A0_player.groundY - D_800EC2A0_player.posY;
            if (d < 0x90) {
                if (d >= 0x31) {
                    memset(&pos2, 0, 8);
                    pos2.vx = D_800EC2A0_player.posX;
                    pos2.vy = D_800BAE38_playerEffect.surfaceY;
                    pos2.vz = D_800EC2A0_player.posZ;
                    pos = pos2;
                    Effect_Spawn_80069918(0x101, &pos);
                    Sound_PlaySE_800878D0(0x9D);
                    D_800BAE38_playerEffect.dripTimer = 0;
                }
            }
        }
    }

    D_800BAE38_playerEffect.inWater = flag;

    if (D_800E69C2_camLookMode == 1) {
        return;
    }

    if (D_800BAE38_playerEffect.splashTimer != 0) {
        D_800BAE38_playerEffect.splashTimer--;
        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY - 0x80;
        pos.vz = D_800EC2A0_player.posZ;
        Effect_Spawn_80069918(0x12, &pos);
        Effect_Spawn_80069918(0x15, &pos);
    }

    if (D_800BAE38_playerEffect.dripTimer != 0) {
        n = 3;

        if ((D_800EC310_playerStateFlags & 0xF0) == 0x40 || D_800BAE38_playerEffect.dripTimer < 10) {
            n = 1;
        }

        for (; n > 0; n--) {
            pos2.vx = D_800EC2A0_player.posX + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            pos2.vy = D_800EC2A0_player.posY - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F);
            pos2.vz = D_800EC2A0_player.posZ + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            Effect_Spawn_80069918(0x11, &pos2);
        }

        D_800BAE38_playerEffect.dripTimer--;
    }

    if (D_800BAE38_playerEffect.inWater != 0) {
        flag2 = (D_800EC2A0_player.moveX != 0) | (D_800EC2A0_player.moveZ != 0);

        if (D_800EC2A0_player.posY - 0x100 < D_800EC2A0_player.waterY && D_800EC2A0_player.waterY < D_800EC2A0_player.posY - 0x40) {
            if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x40 && D_800EC2A0_player.moveY < 0 && D_800BAE38_playerEffect.dripTimer == 0 &&
                D_800EC2A0_player.posY - D_800EC2A0_player.waterY < 0xC8) {
                Player_SplashOut_8006B9B0();
            }

            if (!(D_800EC410_game.frame & 1)) {
                memset(&ringTmp, 0, 8);
                ringTmp.vx = D_800EC2A0_player.posX;
                ringTmp.vy = D_800EC2A0_player.waterY;
                ringTmp.vz = D_800EC2A0_player.posZ;
                ringPos = ringTmp;
                Effect_SpawnWaterGlow_8006EF68(&ringPos);
                rnd = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = rnd;

                if (((rnd >> 8) & 3) == 0) {
                    Effect_SpawnRings_800702E4(&ringPos, D_800B1E04_waterRing, 1, 0, 0);
                }

                if (flag2 || D_800BAE38_playerEffect.splashTimer) {
                    Effect_Spawn_80069918(0x14, D_800B4E40_playerFootPoint);
                }
            }
        }

        if (D_800EC2A0_player.posY - 0x80 < D_800EC2A0_player.waterY) {
            rnd = D_800AE9D2_rand2 * 5 + 1;
            D_800AE9D2_rand2 = rnd;

            if (((rnd >> 8) & 0x1F) == 0) {
                ringPos.vx = D_800EC2A0_player.posX;
                ringPos.vy = D_800BAE3C_waterEffectSurfaceY;
                ringPos.vz = D_800EC2A0_player.posZ;
                Effect_SpawnRings_800702E4(&ringPos, D_800B1E04_waterRing, 1, 0, 0);
            }
        }

        if (D_800EC2A0_player.waterY < D_800EC2A0_player.posY - 0x80) {
            if (flag2 || D_800BAE38_playerEffect.splashTimer) {
                Effect_Spawn_80069918(0x14, D_800B4E40_playerFootPoint);
            }
        }
    }
}

// Swim-boost effects 0x14 (small bubbles, seen in game from Monkey_SpawnSwimBubbles_80039220) and 0x15 just behind Spike (dir / 64) at y - 0x30. Player_Update calls it while the boost timer D_800F5290_swim.boostEffectTimer >= 0xB.
void Player_SwimBoostWake_8006BF70(void) {
    s16 buf[3];

    buf[0] = D_800EC2A0_player.posX - ((s32)((u16)D_800EC2A0_player.dir.vx << 16) >> 22);
    buf[1] = D_800EC2A0_player.posY - 0x30;
    buf[2] = D_800EC2A0_player.posZ - ((s32)((u16)D_800EC2A0_player.dir.vz << 16) >> 22);
    Effect_Spawn_80069918(0x14, buf);
    Effect_Spawn_80069918(0x15, buf);
}

// Script callback D_800B035C_playerScriptCallbacks[1]: Effect_GroundImpact_8006B5D0 (ground impact) at Spike's position. Also called by PlayerAct_Land (long falls and the hip-drop landing state 0x45), Player_Update, Player_HandleContact and Player_SetMode_8007B3D4.
void Player_GroundImpact_8006BFE4(void) {
    Effect_GroundImpact_8006B5D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
}

// ---- Boat splashes -------------------------------------------------------

// Boat splashes (the three BoatRidden callbacks): every other frame a water glow (Effect_SpawnWaterGlow) behind the ridden object D_800B4E84_vehicle, plus a water ring D_800B1E04_waterRing at it every 8th frame (every 16th while a stick is pushed); and splash 0x10F + water ring at an offset to either side (perpendicular to the player's dir) for each of unk8D/unk8C with bit 0x10 set.
void Boat_UpdateSplashes_8006C018(void) {
    Vec3s16 pos;
    Vehicle *boat;
    s32 mask;

    boat = D_800B4E84_vehicle;
    pos.y = boat->posY + 0x20;

    if (!(D_800EC410_game.frame & 1)) {
        mask = ((D_800E53E0_pad.leftMag | D_800E53E0_pad.rightMag) != 0) * 8;
        pos.x = boat->posX - (D_800EC2A0_player.dir.vx / 64);
        pos.z = boat->posZ - (D_800EC2A0_player.dir.vz / 64);
        Effect_SpawnWaterGlow_8006EF68(&pos);

        if (!(D_800EC410_game.frame & (mask + 7))) {
            pos.x = boat->posX;
            pos.z = boat->posZ;
            Effect_SpawnRings_800702E4(&pos, D_800B1E04_waterRing, 1, 0, 0);
        }
    }

    pos.y = boat->posY;

    if (D_800B4E84_vehicle->unk8D & 0x10) {
        pos.x = boat->posX - (D_800EC2A0_player.dir.vz / 20);
        pos.z = boat->posZ + (D_800EC2A0_player.dir.vx / 20);
        Effect_SpawnRings_800702E4(&pos, D_800B1E04_waterRing, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &pos);
    }

    if (D_800B4E84_vehicle->unk8C & 0x10) {
        pos.x = boat->posX + (D_800EC2A0_player.dir.vz / 20);
        pos.z = boat->posZ - (D_800EC2A0_player.dir.vx / 20);
        Effect_SpawnRings_800702E4(&pos, D_800B1E04_waterRing, 1, 0, 0);
        Effect_Spawn_80069918(0x10F, &pos);
    }
}

// ---- Hurt, jump, capture and warp ----------------------------------------

// Ten effect 0x12 (the water effect of Player_UpdateWaterEffects and WaterNet_ShotUpdate_8007C72C) around Spike's body (random x/z within +-0x40, y - 0x80); in game a large pale white-blue cloud round Spike, not discrete bubbles (2026-10-09-ingame-tests-round3/R1-verdicts.tsv). Player_HandleContact, for the knockback in stateFlags class 0xC0 (state 0x4C; the ledger's swimhit run hit Spike while swimming, state 0x46 -> 0x4C).
void Player_SpawnSwimKnockbackEffect_8006C264(void) {
    s32 i;
    Player *p;
    s16 pos[3];

    i = 0;
    p = &D_800EC2A0_player;
    do {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos[0] = (p->posX + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
        pos[1] = p->posY - 0x80;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos[2] = (p->posZ + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
        Effect_Spawn_80069918(0x12, pos);
        i++;
    } while (i < 10);
}

// Effect 0x10C at Spike's body point D_800B4E48_playerBodyPoint (posY - 0x80). Called only by Player_HandleContact, on a kind-11 hit (shape unk24 high byte not 0x6/0xA/0xB) whose shape flags & 0x3FFF are not 0x100.
// Was Player_HitBurst. In game (in-game check, 2026-10-08-ingame-tests-round1/q2-verdicts.tsv) a bright white-yellow ball of light on Spike's back
// that fades out over a few screenshots when he is hit; stubbed, it is gone.
void Player_HitFlash_8006C320(void) {
    Effect_Spawn_80069918(0x10C, &D_800B4E48_playerBodyPoint);
}

// Starts the hurt effect of kind n (D_800BAE38_playerEffect.hurtKind = n, hurtTimer = 50 frames); kind 1 sets colourTarget D_800EC398_playerColourTarget to 0xFF0000, kinds 2/3 to 0. From Player_HandleContact (0x300 -> 1, 0x200 -> 2, 0x400 -> 3) and Player_Update's hazard surfaces 1-3.
void Player_StartHurtEffect_8006C348(int kind) {
    WaterEffect *p = &D_800BAE38_playerEffect;

    p->hurtKind = kind;
    p->hurtTimer = 0x32;

    switch (kind) {
    case 2:
    case 3:
        D_800EC398_playerColourTarget = 0;
        break;
    case 1:
        D_800EC398_playerColourTarget = 0xFF0000;
        break;
    default:
        kind = 0; // dead store, but it shapes the switch code; needed for the byte match
        break;
    }
}

// Runs the hurt effect started by Player_StartHurtEffect_8006C348 while hurtTimer counts down (kind 1: two each of effects 0x24 and 3 around the body; kind 2: effects 2 and 0x1C / 7 plus Effect_SpawnPuffSmall every 4th frame; kind 3: a zigzag at the foot point every 4th frame), then restores colourTarget to 0xFFFFFF.
void Player_UpdateHurtEffect_8006C394(void) {
    Vec3s16 pos;
    Player *p;
    s32 i;
    s32 id;

    if (D_800BAE38_playerEffect.hurtTimer == 0) {
        D_800EC398_playerColourTarget = 0xFFFFFF;
        return;
    }

    D_800BAE38_playerEffect.hurtTimer--;

    switch (D_800BAE38_playerEffect.hurtKind) {
    case 1:
        i = 0;
        p = &D_800EC2A0_player;

        for (; i < 2; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.x = (p->posX + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.y = p->posY - ((D_800AE9D0_rand1 >> 10) + 0x40);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.z = (p->posZ + ((D_800AE9D0_rand1 >> 8) & 0x7F)) - 0x40;
            Effect_Spawn_80069918(0x24, &pos);
            Effect_Spawn_80069918(3, &pos);
        }
        break;
    case 2:
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.x = (D_800EC2A0_player.posX + ((D_800AE9D0_rand1 >> 8) & 0x3F)) - 0x20;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.y = D_800EC2A0_player.posY - (((D_800AE9D0_rand1 >> 8) & 0x3F) + 0x20);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.z = (D_800EC2A0_player.posZ + ((D_800AE9D0_rand1 >> 8) & 0x3F)) - 0x20;
        Effect_Spawn_80069918(2, &pos);
        id = 0x1C;

        if (D_800BAE38_playerEffect.hurtTimer & 1) {
            id = 7;
        }

        Effect_Spawn_80069918(id, &pos);

        if ((D_800BAE3E_hurtEffectTimer & 3) == 0) {
            Effect_SpawnPuffSmall_8006D5E8(&pos);
        }
        break;
    case 3:
        if ((D_800BAE38_playerEffect.hurtTimer & 3) == 0) {
            Effect_SpawnZigzag_80070BD0(D_800B4E40_playerFootPoint, 0, 0, 0x40);
        }
        break;
    }
}

// 2-step jump burst: emitter D_800B1F54_twoStepJumpRing moving with Spike plus two each of effects 4 and 3, all 0x50 above his position (posY - 0x50). Called by PlayerCond_TwoStepJumpPressed when it fires.
void Player_TwoStepJumpBurst_8006C5EC(void) {
    SVECTOR pos;
    SVECTOR sp20;
    SVECTOR move;
    s32 i;

    memset(&sp20, 0, 8);
    sp20.vx = D_800EC2A0_player.posX;
    sp20.vy = D_800EC2A0_player.posY - 0x50;
    sp20.vz = D_800EC2A0_player.posZ;
    pos = sp20;
    memset(&move, 0, 8);
    move.vx = D_800EC2A0_player.moveX;
    move.vy = D_800EC2A0_player.moveY;
    move.vz = D_800EC2A0_player.moveZ;
    sp20 = move;
    Effect_SpawnRings_800702E4(&pos, D_800B1F54_twoStepJumpRing, 1, 0, &sp20);
    i = 0;
    do {
        Effect_Spawn_80069918(4, &pos);
        Effect_Spawn_80069918(3, &pos);
        i++;
    } while (i < 2);
}

// Arms the 0x1E-frame capture effect D_800BAE40_captureEffect at a point 0x40 above arg. Called by Capture_Update_8007C300 as a capture starts (D_800F5234_captureTimer == 0x26) and bns FinalGet_CaptureSequence.
void Capture_StartEffects_8006C704(CapturePosArg *pos) {
    D_800BAE44_captureEffectPos.vx = pos->x;
    D_800BAE44_captureEffectPos.vy = pos->y - 0x40;
    *((u8 *)&D_800BAE44_captureEffectPos - 4) = 0x1E;
    D_800BAE44_captureEffectPos.vz = pos->z;
}

// Runs the capture effect armed by Capture_StartEffects_8006C704: rings, effects 0x112/0x108, a glow and SE 0x36/0x37 at 30, SE 0x38 at 18, SE 0x39 at 14, rings at 5, and a 20 x effect 0x29 burst with SE 0x3A-0x3C at 1.
void Capture_UpdateEffects_8006C734(void) {
    SVECTOR pos;
    SVECTOR v;
    s32 timer;
    s32 i;

    timer = D_800BAE40_captureEffect.timer;
    if (timer == 0) {
        return;
    }

    pos = D_800BAE40_captureEffect.pos;

    if (timer == 30) {
        for (i = 0; i < 3; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vx = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vy = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vz = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            Effect_SpawnRings_800702E4(&pos, &D_800B1B6C_tiltedRingsTemplate, 1, i, &v);
        }

        Effect_SpawnRings_800702E4(&pos, &D_800B1BC0_captureStartRing, 1, 0, 0);
        Effect_Spawn_80069918(0x112, &pos);
        Effect_Spawn_80069918(0x108, &pos);
        Effect_SpawnGlow_8006EDD8(&pos, 1, -600, 0);
        Sound_PlaySE_800878D0(0x36);
        Sound_PlaySE_800878D0(0x37);
    }

    if (timer == 18) {
        Sound_PlaySE_800878D0(0x38);
    }

    if (timer == 14) {
        Sound_PlaySE_800878D0(0x39);
    }

    if (timer == 5) {
        Effect_SpawnRings_800702E4(&pos, &D_800B1B18_lateRingsTemplate, 2, 3, 0);
    }

    if (timer == 1) {
        for (i = 0; i < 20; i++) {
            Effect_Spawn_80069918(0x29, &pos);
        }

        Effect_Spawn_80069918(0x112, &pos);
        Effect_Spawn_80069918(0x109, &pos);
        Effect_Spawn_80069918(0x108, &pos);
        Effect_SpawnRings_800702E4(&pos, &D_800B1A1C_captureEndColumn[0], 1, 2, 0);
        Effect_SpawnRings_800702E4(&pos, &D_800B1A1C_captureEndColumn[1], 1, 0, 0);
        Sound_PlaySE_800878D0(0x3A);
        Sound_PlaySE_800878D0(0x3B);
        Sound_PlaySE_800878D0(0x3C);
    }

    timer--;
    D_800BAE40_captureEffect.timer = timer;
}

// Warp-in effects for player mode 12 (arriving in a stage room, dropped from 0x200 above), keyed on flyWarpTimer: zigzags (and effect 0x112 every 4th frame) at 17-29, SE 8 + 9 at 29, rings at 20, glow + ring at 18 and at 10 (with SE 0xC), 40 x effect 0x29 and SE 0xB at 6, SE 10 at 1.
void Player_WarpInEffects_8006C98C(void) {
    SVECTOR v;
    s32 t;
    s32 i;
    SVECTOR *p;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    t = D_800EC2A0_player.flyWarpTimer;
    D_800BAE20_warpInBoltPos.vx = D_800EC2A0_player.posX + ((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    D_800BAE20_warpInBoltPos.vy = D_800EC2A0_player.posY - ((D_800AE9D0_rand1 >> 11) + 0x60);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    D_800BAE20_warpInBoltPos.vz = D_800EC2A0_player.posZ + ((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
    p = &D_800B4E48_playerBodyPoint;

    if (t == 29) {
        Sound_PlaySE_800878D0(8);
        Sound_PlaySE_800878D0(9);
    }

    if (t >= 17 && t <= 29) {
        for (i = 0; i < 2; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Effect_SpawnZigzag_80070BD0(&D_800BAE20_warpInBoltPos, 0, 0x101, ((D_800AE9D0_rand1 >> 4) & 0xFF0) + 0x400);
        }

        if ((t & 3) == 0) {
            Effect_Spawn_80069918(0x112, p);
        }
    }

    if (t == 20) {
        for (i = 0; i < 3; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vx = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vy = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vz = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            Effect_SpawnRings_800702E4(p, &D_800B1B6C_tiltedRingsTemplate, 1, i * 2, &v);
        }
    }

    if (t == 18) {
        Effect_SpawnGlow_8006EDD8(p, 1, -230, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1D08_ringTemplate1, 1, 0, &D_800EC300_playerDir);
    }

    if (t == 10) {
        Effect_SpawnGlow_8006EDD8(p, 1, 0xF0, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1B18_lateRingsTemplate, 1, 4, 0);
        Sound_PlaySE_800878D0(0xC);
    }

    if (t == 6) {
        for (i = 0; i < 40; i++) {
            Effect_Spawn_80069918(0x29, p);
        }

        Sound_PlaySE_800878D0(0xB);
    }

    if (t == 1) {
        Sound_PlaySE_800878D0(10);
    }
}

// Warp-out effects for player mode 13 (leaving the stage), keyed on the mode timer D_800EC3A0_playerFlyTimer (flyWarpTimer): effect 0x112 at 0 and 4, rings, glow and SE 0xC at 1, 40 x effect 0x29, the column ring D_800B1A70_warpOutColumn and SE 10 at 7.
void Player_WarpOutEffects_8006CC88(void) {
    SVECTOR v;
    s32 t;
    s32 i;
    SVECTOR *p;

    t = D_800EC3A0_playerFlyTimer;
    p = &D_800B4E48_playerBodyPoint;

    if (t < 8 && (t & 3) == 0) {
        Effect_Spawn_80069918(0x112, p);
    }

    if (t == 1) {
        for (i = 0; i < 4; i++) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vx = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vy = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vz = (D_800AE9D0_rand1 >> 4) & 0xFF0;
            Effect_SpawnRings_800702E4(p, &D_800B1B6C_tiltedRingsTemplate, 1, i * 2, &v);
        }

        Effect_SpawnGlow_8006EDD8(p, 1, 0xE0, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1B18_lateRingsTemplate, 2, 4, 0);
        Effect_SpawnRings_800702E4(p, &D_800B1D08_ringTemplate1, 1, 0, &D_800EC300_playerDir);
        Sound_PlaySE_800878D0(0xC);
    }

    if (t == 7) {
        for (i = 0; i < 40; i++) {
            Effect_Spawn_80069918(0x29, p);
        }

        Effect_SpawnRings_800702E4(p, &D_800B1A70_warpOutColumn, 1, 0, 0);
        Sound_PlaySE_800878D0(10);
    }
}

// ---- Gadgets -------------------------------------------------------------

// Effect 0x115 at Spike's body point D_800B4E48_playerBodyPoint pushed ahead by facing and motion, skipped in look / slingshot views. Gadget_Switch after a switch, and Gadget_SetShown_8007CD6C when the gadget's shown flag changes.
// Was Player_GadgetPuff. In game (in-game check, 2026-10-08-ingame-tests-round1/q2-verdicts.tsv) it draws a soft white-green
// glow around Spike's whole body on a gadget switch; stubbed, the glow is gone and nothing else changes.
void Player_GadgetSwitchGlow_8006CE40(void) {
    s16 pos[3];

    if (D_800E6990_cameraCtl.lookMode != 1 && D_800E6990_cameraCtl.slingshotAim != 1) {
        pos[0] = ((BodyPointU16 *)&D_800B4E48_playerBodyPoint)->vx + D_800EC2A0_player.dir.vx / 64 + D_800EC2A0_player.moveX * 4;
        pos[1] = ((BodyPointU16 *)&D_800B4E48_playerBodyPoint)->vy + D_800EC2A0_player.moveY * 4;
        pos[2] = ((BodyPointU16 *)&D_800B4E48_playerBodyPoint)->vz + D_800EC2A0_player.dir.vz / 64 + D_800EC2A0_player.moveZ * 4;
        Effect_Spawn_80069918(0x115, pos);
    }
}

// Ring D_800B1D08_ringTemplate1 and effect 0x116 at Spike's body point D_800B4E48_playerBodyPoint. Only caller Player_SetPush (state 6, pushed).
void Player_PushEffect_8006CEFC(s32 a0, s32 a1, s32 a2) {
    Effect_SpawnRings_800702E4(&D_800B4E48_playerBodyPoint, &D_800B1D08_ringTemplate1, 1, 0, &D_800EC300_playerDir);
    Effect_Spawn_80069918(0x116, &D_800B4E48_playerBodyPoint);
}

// Propeller flight particles: effect 0x30 randomly around Spike at head height (posY - 0x100), effect 4 every 4th frame. Propeller_Update in states 0x83-0x84.
void Propeller_FlightParticles_8006CF50(void) {
    s16 pos[3];

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos[0] = D_800EC2A0_player.posX + (D_800AE9D0_rand1 >> 8) - 0x80;
    pos[1] = D_800EC2A0_player.posY - 0x100;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos[2] = D_800EC2A0_player.posZ + (D_800AE9D0_rand1 >> 8) - 0x80;
    Effect_Spawn_80069918(0x30, pos);

    if (!(D_800EC410_game.frame & 3)) {
        Effect_Spawn_80069918(4, pos);
    }
}

// ---- RC car signal -------------------------------------------------------

// Resets the RC car signal state D_800BAE50_rcSignalEmitter (unk8 = 0, phase = 0x10). Gadget_Switch when switching to gadget 7.
void RCCar_ResetSignal_8006D004(void) {
    D_800BAE50_rcSignalEmitter.unk8 = 0;
    D_800BAE50_rcSignalEmitter.phase = 0x10;
}

// D_800BAE50_rcSignalEmitter = the matrix arg applied to a vector from D_800EC19C_rcRemoteVerts + 0x60, plus the matrix translation. Called by the gadget-7 (RC car) draw RCCar_DrawRemote_80099D24.
void RCCar_SetSignalOrigin_8006D01C(TransMatrixHalves *mat) {
    ApplyMatrixSV(mat, D_800EC19C_rcRemoteVerts + 0x60, &D_800BAE50_rcSignalEmitter);
    D_800BAE50_rcSignalEmitter.vx = D_800BAE50_rcSignalEmitter.vx + mat->transX;
    D_800BAE50_rcSignalEmitter.vy = D_800BAE50_rcSignalEmitter.vy + mat->transY;
    D_800BAE50_rcSignalEmitter.vz = D_800BAE50_rcSignalEmitter.vz + mat->transZ;
}

// RCCar_DrawSignal_8006D0A4's scratchpad work area.
typedef struct {
    s32 otz;
    s32 sxy;
} SignalScratch;

extern s8 D_800EC392_heldGadget;
extern RCCar D_800F5AE0_rcCar;
extern u8 D_800B1C80_signalStripTex[];

extern s32 Game_PlayerInControl_8005DCA8(void);
extern s32 Player_IsSwimming_80068BDC(void);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, u8 *, s32);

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
                w[i].vx = (q->posX * k + (s16)e->vx * (16 - k)) / 16;
                w[i].vy = ((q->posY - 0x20) * k + (s16)e->vy * (16 - k)) / 16;
                w[i].vz = (q->posZ * k + (s16)e->vz * (16 - k)) / 16;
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
