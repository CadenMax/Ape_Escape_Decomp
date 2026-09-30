#include "ctx.h"

typedef struct Vec2 {
    s16 x;
    s16 y;
} Vec2;

typedef union Vec2U {
    s32 w;
    Vec2 v;
} Vec2U;

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8  unk6;
    u8  unk7;
    Vec2U unk8;
} Entry;

extern s32 D_8013F430_level;
extern Entry *D_8013FD24_enemyShots;

void GalaxyMonkey_SpawnEnemyShot_80139508(u16 *pos, Vec2 *dir, s8 kind) {
    Entry *shot;
    s32 i;
    s32 n;

    shot = D_8013FD24_enemyShots;
    n = (D_8013F430_level * 32) / 100;
    if (n > 32) {
        n = 32;
    }
    for (i = 0; i < n; i++, shot++) {
        if (shot->unk7 == 0) {
            shot->unk8.w = *(s32 *)dir;
            shot->unk7 = 1;
            shot->unk6 = kind;
            shot->unk0 = pos[0];
            shot->unk2 = pos[2];
            shot->unk4 = 0xA40;
            shot->unk8.v.x = dir->x;
            shot->unk8.v.y = dir->y;
            if (dir->x == 0 && dir->y == 0) {
                shot->unk8.v.y = 0x1000;
            }
            return;
        }
    }
}
