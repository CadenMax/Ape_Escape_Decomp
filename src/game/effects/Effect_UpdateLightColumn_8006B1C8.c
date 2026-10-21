#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} Vec4h;

typedef struct {
    Vec4h vec;
    s32 timer;                          // 0x08 frames left, 0x10F from Effect_StartLightColumn_8006B37C
} Thing;

extern Thing D_800BAE28_lightColumn;
extern u16 D_800AE9D0_rand1;
extern u8 D_800B1974_lightColumnRings[];

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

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
