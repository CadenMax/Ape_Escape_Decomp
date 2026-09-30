#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    u8 pad[0x14];
} Entry;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Game D_800EC410;

s32 func_80143CB8(Obj *arg0) {
    Entry *p;
    s32 temp;

    p = D_800EC410.spawnEntries + arg0->unk8;
    temp = p->unk2;
    if (temp == 1) {
        arg0->unk2 = temp;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
