#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    u8 timer;                           // 0x00 frames left of the capture effect (0x1E at start, 0 = idle)
    u8 pad1[3];
    Vec8 pos;
} StateAE40;

typedef struct {
    u8 pad[0x54];
} Tmpl;

extern u16 D_800AE9D0_rand1;
extern StateAE40 D_800BAE40_captureEffect;
extern s32 D_800B1B6C_tiltedRingsTemplate;
extern s32 D_800B1BC0_captureStartRing;
extern s32 D_800B1B18_lateRingsTemplate;
extern Tmpl D_800B1A1C_captureEndColumn[];

extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);
extern void Sound_PlaySE_800878D0(s32 arg0);

// Runs the capture effect armed by Capture_StartEffects_8006C704: rings, effects 0x112/0x108, a glow and SE 0x36/0x37 at 30, SE 0x38 at 18, SE 0x39 at 14, rings at 5, and a 20 x effect 0x29 burst with SE 0x3A-0x3C at 1.
void Capture_UpdateEffects_8006C734(void) {
    Vec8 pos;
    Vec8 v;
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
