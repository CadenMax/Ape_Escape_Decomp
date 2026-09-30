#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Thing;

typedef struct Entry {
    s8 unk0[0x16];
    s16 unk16;
} Entry;

extern Game D_800EC410_game;

extern s32 Camera_DisableAllZones_8004BD2C(s32, Thing *);

s32 Gimmick_CamZonesOffInit_8013DE4C(Thing *arg0) {
    s32 temp;
    s32 cond;
    Entry *p;

    temp = arg0->unk8;
    p = (Entry *)((s8 *)D_800EC410_game.spawnEntries + temp * 0x18);
    cond = p->unk16 < arg0->unkA;
    arg0->unk2 = 0;
    if (!cond) {
        arg0->unk2 = 2;
        Camera_DisableAllZones_8004BD2C(temp, arg0);
    }
    return 0;
}
