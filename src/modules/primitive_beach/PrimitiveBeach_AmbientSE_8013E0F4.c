#include "ctx.h"

typedef struct {
    u8 pad0[0x134];
    u8 mode;
    u8 pad135[0x12B];
    s16 x;
} Extra;

extern struct {
    u8 pad0[0x8000];
    Extra extra;
} D_800EC410_game;
extern u8 D_800E69C8_camRadarView;
extern s16 D_800EC2C4_playerPosX;
extern s16 D_8013E9A4_ambientSePhase, D_8013E9A6_ambientSeTimer;
extern s32 Sound_PlaySEAt_80087AF8(s32, SVECTOR *);

s32 PrimitiveBeach_AmbientSE_8013E0F4(void) {
    SVECTOR pos;
    u32 base = (u32)&D_800EC410_game;
    Extra *extra;

    extra = (Extra *)(base + 0x8000);
    if (extra->mode == 24 || D_800E69C8_camRadarView == 1) {
        pos.vx = extra->x;
    } else {
        pos.vx = D_800EC2C4_playerPosX;
    }

    pos.vy = -2048;
    pos.vz = -4608;

    if (D_8013E9A4_ambientSePhase == 0) {
        if (D_8013E9A6_ambientSeTimer == 120) {
            Sound_PlaySEAt_80087AF8(172, &pos);
            D_8013E9A4_ambientSePhase = 1;
            D_8013E9A6_ambientSeTimer = 0;
        }
    } else {
        if (D_8013E9A6_ambientSeTimer == 70) {
            Sound_PlaySEAt_80087AF8(173, &pos);
            D_8013E9A4_ambientSePhase = 0;
            D_8013E9A6_ambientSeTimer = 0;
        }
    }

    D_8013E9A6_ambientSeTimer++;
    return 0;
}
