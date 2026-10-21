#include "ctx.h"

typedef struct Blob8 {
    s8 unk0[8];
} Blob8;

typedef struct Struct800BAE28 {
    Blob8 pos;                          // 0x00 column base
    s32 timer;                          // 0x08 frames of follow-up effects left (0x10F)
} Struct800BAE28;

extern Struct800BAE28 D_800BAE28_lightColumn;
extern s32 D_800B1D08_ringTemplate1;

extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(void *arg0);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// Was Effect_BigBurst. Starts the light column at a point (in game, Jungle River: a tall blue-white column of
// light rises from the type-0x19 platform for 0x10F frames; in-game check 2026-10-09): 40 x effect 0x29, effect 0x112, 2 copies of ring template D_800B1D08_ringTemplate1, starts Effect_UpdateLightColumn_8006B1C8's 0x10F-frame timer, Camera_Shake(1), SE 0xA7.
void Effect_StartLightColumn_8006B37C(Blob8 *pos) {
    s32 i;

    i = 0;
    do {
        Effect_Spawn_80069918(0x29, pos);
        i++;
    } while (i < 0x28);

    Effect_Spawn_80069918(0x112, pos);
    Effect_SpawnRings_800702E4(pos, &D_800B1D08_ringTemplate1, 2, 0, (void *)0);
    D_800BAE28_lightColumn.pos = *pos;
    D_800BAE28_lightColumn.timer = 0x10F;
    Camera_Shake_80048A20((void *)1);
    Sound_PlaySE_800878D0(0xA7);
}
