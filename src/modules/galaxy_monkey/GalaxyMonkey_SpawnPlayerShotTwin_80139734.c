#include "ctx.h"

typedef struct {
    s32 x;
    s32 y;
} Vec2i;

typedef struct {
    u16 vx;                             // shot direction x (the player aimDir SVECTOR)
    u16 vy;                             // shot direction y
} Extent;

typedef struct {
    s32 pad0[16];
    s32 aX;
    s32 aY;
    s32 pad1[2];
    s32 bX;
    s32 bY;
} Scratch;

extern void GalaxyMonkey_SpawnPlayerShot_801396AC(Vec2i *arg0, Extent *arg1, void *arg2);

void GalaxyMonkey_SpawnPlayerShotTwin_80139734(Vec2i *pos, Extent *dir, void *player) {
    Scratch *scr;
    s32 h;
    s32 v;
    s32 x;
    s32 y;

    scr = (Scratch *)0x1F800000;
    h = (s32)(dir->vy << 16) >> 22;
    x = pos->x;
    scr->aX = x - h;
    scr->bX = x + h;
    v = (s32)(dir->vx << 16) >> 22;
    y = pos->y;
    scr->aY = y + v;
    scr->bY = y - v;
    GalaxyMonkey_SpawnPlayerShot_801396AC((Vec2i *)&scr->aX, dir, player);
    GalaxyMonkey_SpawnPlayerShot_801396AC((Vec2i *)&scr->bX, dir, player);
}
