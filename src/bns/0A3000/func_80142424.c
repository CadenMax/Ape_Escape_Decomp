#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
} Unk18;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

extern Game D_800EC410;
extern s16 D_800AFB02;

s32 func_80142424(Arg0 *arg0) {
    Arg0 *p = arg0;
    Unk18 *e;
    s32 temp;

    if (p->unk2 == 0) {
        e = D_800EC410.spawnEntries + p->unk8;
        temp = e->unk2;
        if (temp == 1) {
            p->unk2 = temp;
            D_800AFB02 = temp;
        }
    }
    return 0;
}
