#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s32 unk0;
    s16 unk4;
} Arg0;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern void Effect_Spawn_80069918(s32, Vec3s *);

s32 Gimmick_EffectColumn_80142810(Arg0 *arg0) {
    Vec3s sp10;
    RoomObj *sd;
    s32 step;
    s32 i;

    sd = D_800EC410_game.roomObjs + arg0->unk4;
    step = -0x900 - sd->y;
    if (step > 0x6E8) {
        step = 0x6E8;
    }
    for (i = 0; i < 20; i++) {
        sp10.x = sd->x + ((s32)(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * (s16)sd->sizeX)) / 255 - (s16)sd->sizeX / 2;
        sp10.y = 0xF6E0 - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) - (i * step) / 20;
        sp10.z = sd->z + ((s32)(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * (s16)sd->sizeZ)) / 255 - (s16)sd->sizeZ / 2;
        Effect_Spawn_80069918(5, &sp10);
    }
    return 0;
}
