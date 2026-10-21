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

// Type0A height (only caller: ZakoAI_Type0A_Bob_8013DAD8, with the player-height step clamped to -5..5 and a target y): y = target + step; if Room_AreaAt(x, y, z) >> 12 == 1 and |velY + step| < 0x300, posY = min(ground - 0x96, y + 0x12C) (velY += step when y + 0x12C is used); otherwise, on frames where frame % 30 is 0 or 5 (twice per 30 frames), spawns Effect_SpawnRings_800702E4(D_800B1E04_waterRing) at (x, -0x8E4, z). ZakoAI_Type0A_FrontEffect uses the same -0x8E4 height.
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
