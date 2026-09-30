#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC[22];
} SpawnData;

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

extern u16 D_800AE9D0;
extern Game D_800EC410;
extern void Effect_Spawn_80069918(s32, Vec3s *);

s32 func_80142810(Arg0 *arg0) {
    Vec3s sp10;
    SpawnData *sd;
    s32 step;
    s32 i;

    sd = D_800EC410.roomObjs + arg0->unk4;
    step = -0x900 - sd->unk2;
    if (step > 0x6E8) {
        step = 0x6E8;
    }
    for (i = 0; i < 20; i++) {
        sp10.x = sd->unk0 + ((s32)(((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) * (s16)sd->unk6)) / 255 - (s16)sd->unk6 / 2;
        sp10.y = 0xF6E0 - (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 0x3F) - (i * step) / 20;
        sp10.z = sd->unk4 + ((s32)(((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) * (s16)sd->unkA)) / 255 - (s16)sd->unkA / 2;
        Effect_Spawn_80069918(5, &sp10);
    }
    return 0;
}
