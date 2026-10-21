#include "ctx.h"

typedef struct Struct8006EE9C {
    u8 unk0[8];
    u16 kind;                           // same as Effect_SpawnGlow_8006EDD8's UnkF50D0.kind
    u8 life;                            // same as Effect_SpawnGlow_8006EDD8's UnkF50D0.life
    u8 delay;                           // same as Effect_SpawnGlow_8006EDD8's UnkF50D0.delay
    u16 scale;                          // same as Effect_SpawnGlow_8006EDD8's UnkF50D0.scale
    u16 targetScale;                    // same as Effect_SpawnGlow_8006EDD8's UnkF50D0.targetScale
} Struct8006EE9C;

extern Struct8006EE9C D_800F50D0_glows[8];
extern void Effect_DrawTexturedSphere_8006E614(Struct8006EE9C *arg0, s32 arg1, s32 arg2, s32 arg3);

// Updates the 8 D_800F50D0_glows entries, drawing each as a textured sphere with Effect_DrawTexturedSphere_8006E614 in a fading grey. Called by Effects_UpdatePools_8006AA58.
void Effect_UpdateGlows_8006EE9C(void) {
    s32 i;
    s32 r;
    u8 c;

    for (i = 0; i < 8; i++) {
        if (D_800F50D0_glows[i].life != 0) {
            if (D_800F50D0_glows[i].delay != 0) {
                D_800F50D0_glows[i].delay = D_800F50D0_glows[i].delay - 1;
            } else {
                c = D_800F50D0_glows[i].life * 6;
                D_800F50D0_glows[i].life = D_800F50D0_glows[i].life - 1;
                Effect_DrawTexturedSphere_8006E614(&D_800F50D0_glows[i], D_800F50D0_glows[i].scale, D_800F50D0_glows[i].kind, (c << 16) | (c << 8) | c);
                r = D_800F50D0_glows[i].scale * 7 + D_800F50D0_glows[i].targetScale;
                if (r < 0) {
                    r += 7;
                }

                D_800F50D0_glows[i].scale = r >> 3;
            }
        }
    }
}
