#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410_game;
extern u8 D_800B1E04_waterRing;

extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);

// // Type0A height (called by ZakoAI_Type0A_Bob_8013DAD8 with the clamped player-height step and a target y): if Room_AreaAt(x, y, z) >> 12 == 1 and the step is small, posY = min(ground - 0x96, target + 0x12C); otherwise every 30 frames (frame % 30 == 0 or 5) spawns Effect_SpawnRings_800702E4(D_800B1E04_waterRing) at (x, -0x8E4, z). -0x8E4 is also the height ZakoAI_Type0A_FrontFx uses, probably the water surface.
void ZakoAI_Type0A_SetHeight_8013D9A4(Zako *actor, s32 step, s32 targetY) {
    Vec3s pos;
    s32 y;
    s32 dv;
    s32 groundY;
    s32 maxY;
    u32 m;

    y = targetY + step;
    if ((u32) (Room_AreaAt_80079858(actor->posX, y, actor->posZ) & 0xFFFF) >> 12 == 1) {
        dv = actor->velY + step;
        if (dv < 0) {
            dv = -dv;
        }
        if (dv < 0x300) {
            groundY = Zako_GetGroundY_80056C78(actor, 0, 0, 0) - 0x96;
            maxY = y + 0x12C;
            if (groundY < maxY) {
                actor->posY = groundY;
                return;
            }
            actor->posY = maxY;
            actor->velY = actor->velY + step;
        }
    } else {
        m = D_800EC410_game.frame;
        m = m % 30;
        if (m == 0 || m == 5) {
            pos.x = actor->posX;
            pos.y = -0x8E4;
            pos.z = actor->posZ;
            Effect_SpawnRings_800702E4(&pos, &D_800B1E04_waterRing, 1, 0, 0);
        }
    }
}
