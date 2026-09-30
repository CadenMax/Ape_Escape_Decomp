#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
} Entity;

typedef struct SpawnEntry {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} TableEntry;

extern Game D_800EC410;

extern void func_8008FD10(s32 arg0, Entity *arg1);

s32 func_801426B4(Entity *arg0) {
    TableEntry *p;

    p = &D_800EC410.spawnEntries[arg0->unk08];
    if (p->unk16 > arg0->unk0A) {
        func_8008FD10(arg0->unk0E, arg0);
        func_8008FD10(arg0->unk10, arg0);
        arg0->unk02 = 2;
    } else {
        arg0->unk02 = 0;
    }
    return 0;
}
