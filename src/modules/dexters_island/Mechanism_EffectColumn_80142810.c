#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s32 unk0;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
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

s32 Mechanism_EffectColumn_80142810(Arg0 *self) {
    Vec3s pos;
    RoomObj *obj;
    s32 step;
    s32 i;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    step = -0x900 - obj->y;
    if (step > 0x6E8) {
        step = 0x6E8;
    }

    for (i = 0; i < 20; i++) {
        pos.x = obj->x + ((s32)(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * (s16)obj->sizeX)) / 255 - (s16)obj->sizeX / 2;
        pos.y = 0xF6E0 - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) - (i * step) / 20;
        pos.z = obj->z + ((s32)(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * (s16)obj->sizeZ)) / 255 - (s16)obj->sizeZ / 2;
        Effect_Spawn_80069918(5, &pos);
    }

    return 0;
}
