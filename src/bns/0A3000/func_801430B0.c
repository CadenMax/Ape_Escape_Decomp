#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    char unk0[0x18];
    u16 unk18;
    char unk1A[0x1E];
} StructA;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    char unk4[0x14];
} StructB;

typedef struct Entity801430B0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Entity801430B0;

extern Game D_800EC410;
extern s16 func_800879B8(s32 arg0, s32 arg1);

s32 func_801430B0(Entity801430B0 *arg0) {
    StructA *temp;
    StructB *temp2;

    temp = &D_800EC410.roomObjs[arg0->unk4];
    temp->unk18 |= 0x8000;
    temp2 = &D_800EC410.spawnEntries[arg0->unk8];
    if (temp2->unk2 == 1) {
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
        arg0->unk16 = func_800879B8(1, 0x66);
    }
    arg0->unk6 = 0;
    return 0;
}
